#include "vesc_client.h"

#include <cstring>

namespace vesc {

const char* statusName(Status status) noexcept
{
  switch (status) {
  case Status::OK: return "ok";
  case Status::TIMEOUT: return "timeout";
  case Status::BUSY: return "busy";
  case Status::NOT_STARTED: return "not started";
  case Status::TOO_LARGE: return "too large";
  case Status::WRITE_FAILED: return "write failed";
  case Status::CANCELLED: return "cancelled";
  }
  return "unknown";
}

Client::Client() noexcept
{
  m_decoder.setSink([this](const uint8_t* payload, size_t size) { onPayload(payload, size); });
}

void Client::begin(Stream* stream, Clock clock) noexcept
{
  cancelAll();
  m_stream = stream;
  m_clock = clock;
  m_decoder.reset();
  m_lastByteMs = now();
  m_lastFrameMs = 0;
  m_heardAnything = false;
}

Status Client::writeFrame(Command command, const uint8_t* body, size_t bodySize) noexcept
{
  if (!m_stream || !m_clock)
    return Status::NOT_STARTED;

  Writer w(m_txPayload.data(), m_txPayload.size());
  if (m_canId != 0) {
    w.u8(static_cast<uint8_t>(Command::FORWARD_CAN));
    w.u8(m_canId);
  }
  w.u8(static_cast<uint8_t>(command));
  w.bytes(body, bodySize);
  if (!w.ok())
    return Status::TOO_LARGE;

  const size_t frameSize = encodeFrame(m_txPayload.data(), w.size(), m_txFrame.data(), m_txFrame.size());
  if (frameSize == 0)
    return Status::TOO_LARGE;

  const size_t written = m_stream->write(m_txFrame.data(), frameSize);
  if (written != frameSize)
    return Status::WRITE_FAILED;

  m_stats.framesSent++;
  return Status::OK;
}

Status Client::send(Command command, const uint8_t* body, size_t bodySize) noexcept
{
  const Status s = writeFrame(command, body, bodySize);
  if (s != Status::OK)
    m_stats.refused++;
  return s;
}

Status Client::request(Command command, const uint8_t* body, size_t bodySize, ReplyHandler handler,
    uint32_t timeoutMs) noexcept
{
  Status status = Status::OK;
  Pending* free = nullptr;

  if (!m_stream || !m_clock) {
    status = Status::NOT_STARTED;
  } else {
    for (auto& p : m_pending) {
      if (p.used && p.reply == command) {
        status = Status::BUSY; // rule 1: replies carry no id, so one per command
        break;
      }
      if (!p.used && !free)
        free = &p;
    }
    if (status == Status::OK && !free)
      status = Status::BUSY;
  }

  if (status == Status::OK)
    status = writeFrame(command, body, bodySize);

  if (status != Status::OK) {
    m_stats.refused++;
    if (handler)
      handler(status, Packet {});
    return status;
  }

  free->used = true;
  free->reply = command;
  free->sentMs = now();
  free->timeoutMs = timeoutMs;
  free->handler = std::move(handler);
  return Status::OK;
}

bool Client::isPending(Command reply) const noexcept
{
  for (const auto& p : m_pending)
    if (p.used && p.reply == reply)
      return true;
  return false;
}

size_t Client::pendingCount() const noexcept
{
  size_t n = 0;
  for (const auto& p : m_pending)
    if (p.used)
      n++;
  return n;
}

void Client::complete(Pending& slot, Status status, const Packet& packet) noexcept
{
  // Free the slot before the handler runs, so the handler may send the next request (rule 6).
  ReplyHandler handler = std::move(slot.handler);
  slot.handler = nullptr;
  slot.used = false;
  if (handler)
    handler(status, packet);
}

void Client::cancelAll() noexcept
{
  for (auto& p : m_pending)
    if (p.used)
      complete(p, Status::CANCELLED, Packet {});
}

int Client::listen(Command command, Listener listener) noexcept
{
  for (size_t i = 0; i < m_listeners.size(); i++) {
    auto& l = m_listeners[i];
    if (!l.used) {
      l.used = true;
      l.all = false;
      l.command = command;
      l.fn = std::move(listener);
      return static_cast<int>(i);
    }
  }
  return -1;
}

int Client::listenAll(Listener listener) noexcept
{
  const int id = listen(Command::FW_VERSION, std::move(listener));
  if (id >= 0)
    m_listeners[static_cast<size_t>(id)].all = true;
  return id;
}

void Client::unlisten(int id) noexcept
{
  if (id < 0 || static_cast<size_t>(id) >= m_listeners.size())
    return;
  auto& l = m_listeners[static_cast<size_t>(id)];
  l.used = false;
  l.fn = nullptr;
}

void Client::onPayload(const uint8_t* payload, size_t size) noexcept
{
  if (size == 0)
    return;

  const uint32_t t = now();
  m_lastFrameMs = t;
  m_heardAnything = true;
  m_stats.framesReceived++;

  const Packet packet { payload, size };
  const Command command = packet.command();
  bool heard = false;

  // Rule 2: the pending request of this command, if any.
  for (auto& p : m_pending) {
    if (p.used && p.reply == command) {
      m_stats.repliesMatched++;
      heard = true;
      complete(p, Status::OK, packet);
      break;
    }
  }

  // Rule 3: every listener, matched or not.
  for (auto& l : m_listeners) {
    if (l.used && l.fn && (l.all || l.command == command)) {
      heard = true;
      l.fn(packet);
    }
  }

  // Rule 4.
  if (!heard)
    m_stats.unsolicited++;
}

void Client::expire() noexcept
{
  const uint32_t t = now();
  for (auto& p : m_pending) {
    // Unsigned difference is correct across the 49-day wrap of millis().
    if (p.used && static_cast<uint32_t>(t - p.sentMs) >= p.timeoutMs) {
      m_stats.timeouts++;
      complete(p, Status::TIMEOUT, Packet {});
    }
  }
}

void Client::poll() noexcept
{
  if (m_inPoll || !m_stream || !m_clock)
    return;
  m_inPoll = true;

  size_t budget = MAX_BYTES_PER_POLL;
  bool gotBytes = false;
  while (budget > 0 && m_stream->available() > 0) {
    const int b = m_stream->read();
    if (b < 0)
      break;
    gotBytes = true;
    m_decoder.push(static_cast<uint8_t>(b));
    budget--;
  }

  const uint32_t t = now();
  if (gotBytes) {
    m_lastByteMs = t;
  } else if (m_decoder.buffered() > 0 && static_cast<uint32_t>(t - m_lastByteMs) >= RESYNC_IDLE_MS) {
    m_decoder.resync();
    m_lastByteMs = t;
  }

  expire();
  m_inPoll = false;
}

Stats Client::stats() const noexcept
{
  Stats s = m_stats;
  const auto& c = m_decoder.counters();
  s.crcErrors = c.crcErrors;
  s.framingErrors = c.framingErrors;
  s.droppedBytes = c.droppedBytes;
  return s;
}

}
