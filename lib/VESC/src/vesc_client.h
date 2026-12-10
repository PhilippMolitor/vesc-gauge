#pragma once

// Asynchronous VESC client: several requests in flight, replies matched by command, timeouts, and
// listeners for every packet including the ones nobody asked for (docs/vesc.md, The client).
// Single-threaded: call every method from the main loop. Headless: Stream comes from Arduino on the
// device and from test/include on the host.

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>

#include <Stream.h>

#include "vesc_codec.h"
#include "vesc_commands.h"
#include "vesc_protocol.h"

namespace vesc {

constexpr size_t MAX_PENDING = 8;
constexpr size_t MAX_LISTENERS = 8;
constexpr uint32_t DEFAULT_TIMEOUT_MS = 100;
// With bytes buffered and nothing new for this long, the decoder gives up on the frame it collects.
constexpr uint32_t RESYNC_IDLE_MS = 20;
// Bytes read per poll at most, so a flooded line cannot hold the loop. 115200 baud is ~12 bytes/ms.
constexpr size_t MAX_BYTES_PER_POLL = 1024;

enum class Status : uint8_t {
  OK = 0,
  TIMEOUT, // no reply within the request's timeout
  BUSY, // a request for the same reply command is already pending, or the table is full
  NOT_STARTED, // begin() was not called
  TOO_LARGE, // the frame does not fit MAX_PAYLOAD
  WRITE_FAILED, // the stream took fewer bytes than the frame
  CANCELLED, // cancelAll() or begin() dropped the request
};

const char* statusName(Status status) noexcept;

using Clock = uint32_t (*)();
using ReplyHandler = std::function<void(Status status, const Packet& reply)>;
using Listener = std::function<void(const Packet& packet)>;

struct Stats {
  uint32_t framesSent { 0 };
  uint32_t framesReceived { 0 };
  uint32_t crcErrors { 0 };
  uint32_t framingErrors { 0 };
  uint32_t droppedBytes { 0 };
  uint32_t repliesMatched { 0 };
  uint32_t timeouts { 0 };
  uint32_t refused { 0 }; // BUSY, TOO_LARGE, WRITE_FAILED, NOT_STARTED
  uint32_t unsolicited { 0 }; // neither a reply to a pending request nor heard by a listener
};

class Client {
  public:
  Client() noexcept;
  Client(const Client&) = delete;
  Client& operator=(const Client&) = delete;

  // Starts (or restarts) on a stream with a millisecond clock. Pending requests are cancelled.
  void begin(Stream* stream, Clock clock) noexcept;

  // CAN id to forward every later frame to; 0 talks to the VESC on the UART itself.
  void setCanId(uint8_t canId) noexcept { m_canId = canId; }
  uint8_t canId() const noexcept { return m_canId; }

  // Sends a command that has no reply (ALIVE, setters). Takes no pending slot.
  Status send(Command command, const uint8_t* body = nullptr, size_t bodySize = 0) noexcept;

  // Sends a command and calls handler once: with OK and the reply, or with an error and an empty packet.
  // The handler may be called from inside this call (on a refusal) or later from poll().
  Status request(Command command, const uint8_t* body, size_t bodySize, ReplyHandler handler,
      uint32_t timeoutMs = DEFAULT_TIMEOUT_MS) noexcept;
  Status request(Command command, ReplyHandler handler, uint32_t timeoutMs = DEFAULT_TIMEOUT_MS) noexcept
  {
    return request(command, nullptr, 0, std::move(handler), timeoutMs);
  }

  bool isPending(Command reply) const noexcept;
  size_t pendingCount() const noexcept;
  // Completes every pending request with CANCELLED.
  void cancelAll() noexcept;

  // Hears every packet with this command id, replies included. Returns an id for unlisten, or -1 when full.
  // Set listeners up at start; do not add or remove one from inside a callback.
  int listen(Command command, Listener listener) noexcept;
  // Hears every packet.
  int listenAll(Listener listener) noexcept;
  void unlisten(int id) noexcept;

  // Reads available bytes, delivers replies and packets, expires timed-out requests. Call every loop tick.
  void poll() noexcept;

  uint32_t now() const noexcept { return m_clock ? m_clock() : 0; }
  // Time of the last valid frame, any command. 0 before the first.
  uint32_t lastFrameMs() const noexcept { return m_lastFrameMs; }
  bool heardAnything() const noexcept { return m_heardAnything; }
  Stats stats() const noexcept;

  private:
  struct Pending {
    bool used { false };
    Command reply { Command::FW_VERSION };
    uint32_t sentMs { 0 };
    uint32_t timeoutMs { 0 };
    ReplyHandler handler;
  };

  struct ListenerSlot {
    bool used { false };
    bool all { false };
    Command command { Command::FW_VERSION };
    Listener fn;
  };

  Status writeFrame(Command command, const uint8_t* body, size_t bodySize) noexcept;
  void onPayload(const uint8_t* payload, size_t size) noexcept;
  void expire() noexcept;
  void complete(Pending& slot, Status status, const Packet& packet) noexcept;

  Stream* m_stream { nullptr };
  Clock m_clock { nullptr };
  uint8_t m_canId { 0 };
  Decoder m_decoder;
  std::array<Pending, MAX_PENDING> m_pending {};
  std::array<ListenerSlot, MAX_LISTENERS> m_listeners {};
  std::array<uint8_t, MAX_FRAME> m_txFrame {};
  std::array<uint8_t, MAX_PAYLOAD> m_txPayload {};
  uint32_t m_lastByteMs { 0 };
  uint32_t m_lastFrameMs { 0 };
  bool m_heardAnything { false };
  bool m_inPoll { false };
  Stats m_stats;
};

}
