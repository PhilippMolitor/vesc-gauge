#pragma once

// Sends queued WiZmote buttons without blocking (docs/wled.md, How it talks).
// A state machine the main loop polls: each poll returns at most one radio action (switch channel or send a packet),
// and waiting for the send callback is a state, never a busy wait. Headless.

#include <stddef.h>
#include <stdint.h>

#include "wizmote.h"

namespace wled {

class Sender {
  public:
  static constexpr size_t QUEUE_SIZE = 16; // holds QUEUE_SIZE - 1 buttons
  static constexpr uint8_t REPEATS = 3; // ESP-NOW broadcasts have no acknowledgement: send each packet 3 times
  static constexpr uint32_t TX_TIMEOUT_US = 10000; // give up on a send callback after 10 ms

  enum class ActionType : uint8_t {
    NONE, // nothing to do now
    SET_CHANNEL, // switch the radio to `channel`
    SEND, // send `packet` (`len` bytes), then report with send_result
  };

  struct Action {
    ActionType type = ActionType::NONE;
    uint8_t channel = 0;
    const uint8_t* packet = nullptr;
    size_t len = 0;
  };

  explicit Sender(uint32_t first_seq = 0)
      : m_seq(first_seq)
  {
  }

  // Queues a button. False when the queue is full; the button is dropped.
  bool enqueue(uint8_t button);
  // Drops every queued button and stops the one being sent.
  void clear();
  // 0: send every packet on channels 1 to 14 in turn. 1 to 14: only there. Others are ignored.
  // Applies from the next button on.
  void set_channel(uint8_t channel);
  uint8_t channel() const { return m_channel; }

  // Advances the state machine. `tx_done` is true when the send callback fired since the last SEND.
  Action poll(uint32_t now_us, bool tx_done);
  // After a SEND action: whether the radio accepted the packet. A refused packet is not waited for.
  void send_result(bool accepted, uint32_t now_us);

  // True while a button is being sent or waits in the queue.
  bool busy() const { return m_state != State::IDLE || m_head != m_tail; }
  size_t queued() const { return (m_head + QUEUE_SIZE - m_tail) % QUEUE_SIZE; }
  uint32_t last_seq() const { return m_seq; }
  uint32_t timeouts() const { return m_timeouts; }

  private:
  enum class State : uint8_t { IDLE, CHANNEL, SEND, WAIT };

  // Moves to the next repeat, channel or button after a send finished.
  void advance();
  uint8_t target_channel() const { return m_scan ? m_scan_channel : m_channel; }

  uint8_t m_queue[QUEUE_SIZE] = {};
  size_t m_head = 0;
  size_t m_tail = 0;

  uint8_t m_channel = 0;
  uint8_t m_radio_channel = 0; // what the radio is set to; 0: unknown
  State m_state = State::IDLE;
  bool m_scan = false; // the current button is being scanned
  uint8_t m_scan_channel = WLED_ESP_NOW_CHANNEL_MIN;
  uint8_t m_repeat = 0;
  uint32_t m_sent_us = 0;
  bool m_accepted = false;
  uint32_t m_seq;
  uint32_t m_timeouts = 0;
  uint8_t m_packet[wizmote::PACKET_SIZE] = {};
  size_t m_len = 0;
};

} // namespace wled
