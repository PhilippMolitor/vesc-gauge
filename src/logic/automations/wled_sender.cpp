#include "wled_sender.h"

namespace wled {

bool Sender::enqueue(uint8_t button)
{
  const size_t next = (m_head + 1) % QUEUE_SIZE;
  if (next == m_tail)
    return false;
  m_queue[m_head] = button;
  m_head = next;
  return true;
}

void Sender::clear()
{
  m_head = m_tail = 0;
  m_state = State::IDLE;
}

void Sender::set_channel(uint8_t channel)
{
  if (channel <= WLED_ESP_NOW_CHANNEL_MAX)
    m_channel = channel;
}

void Sender::advance()
{
  m_repeat++;
  if (m_repeat < REPEATS) {
    m_state = State::SEND;
    return;
  }
  m_repeat = 0;
  if (m_scan && m_scan_channel < WLED_ESP_NOW_CHANNEL_MAX) {
    m_scan_channel++;
    m_state = State::CHANNEL;
    return;
  }
  m_state = State::IDLE;
}

Sender::Action Sender::poll(uint32_t now_us, bool tx_done)
{
  Action action;
  // Each pass either returns an action or changes state; a few passes reach the next action.
  for (int pass = 0; pass < 4; pass++) {
    switch (m_state) {
    case State::IDLE: {
      if (m_head == m_tail)
        return action;
      const uint8_t button = m_queue[m_tail];
      m_tail = (m_tail + 1) % QUEUE_SIZE;
      m_seq++;
      m_len = wizmote::encode(m_packet, sizeof(m_packet), m_seq, button);
      m_scan = m_channel == 0;
      m_scan_channel = WLED_ESP_NOW_CHANNEL_MIN;
      m_repeat = 0;
      m_state = State::CHANNEL;
      break;
    }
    case State::CHANNEL:
      m_state = State::SEND;
      if (m_radio_channel != target_channel()) {
        m_radio_channel = target_channel();
        action.type = ActionType::SET_CHANNEL;
        action.channel = m_radio_channel;
        return action;
      }
      break;
    case State::SEND:
      m_state = State::WAIT;
      m_sent_us = now_us;
      m_accepted = false;
      action.type = ActionType::SEND;
      action.packet = m_packet;
      action.len = m_len;
      return action;
    case State::WAIT:
      if (!m_accepted || tx_done) {
        advance();
        break;
      }
      if (now_us - m_sent_us >= TX_TIMEOUT_US) {
        m_timeouts++;
        advance();
        break;
      }
      return action;
    }
  }
  return action;
}

void Sender::send_result(bool accepted, uint32_t now_us)
{
  if (m_state != State::WAIT)
    return;
  m_accepted = accepted;
  m_sent_us = now_us;
}

} // namespace wled
