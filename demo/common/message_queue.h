// Common utilities for AISF Tracer demos
// message_queue.h - Simple file-based message queue for cross-process communication

#ifndef DEMO_COMMON_MESSAGE_QUEUE_H
#define DEMO_COMMON_MESSAGE_QUEUE_H

#include <string>
#include <map>

namespace demo {

/// Message - Structure for inter-process messages with trace context
struct Message {
    std::string body;                                   // Message payload
    std::map<std::string, std::string> trace_headers;   // W3C trace context headers

    Message() = default;
    explicit Message(const std::string& b) : body(b) {}
};

/// MessageQueue - Simple file-based message queue for IPC
/// Uses files in /tmp/ for communication between processes
class MessageQueue {
public:
    /// Constructor
    /// @param queue_name Unique name for the queue (used as filename)
    /// @param clear_on_start Whether to clear existing messages on start (default: true for sender)
    explicit MessageQueue(const std::string& queue_name, bool clear_on_start = true);

    /// Destructor
    ~MessageQueue();

    /// Send a message to the queue
    /// @param msg The message to send
    void Send(const Message& msg);

    /// Receive a message from the queue
    /// Blocks until a message is available
    /// @return The received message
    Message Receive();

    /// Check if there are messages available
    /// @return true if messages are available
    bool HasMessage();

    /// Clear all messages from the queue
    void Clear();

    /// Get the queue path
    /// @return The path to the queue file
    std::string GetQueuePath() const { return queue_path_; }

private:
    std::string queue_path_;
    std::string queue_dir_;
    int sequence_;  // Message sequence number
};

}  // namespace demo

#endif  // DEMO_COMMON_MESSAGE_QUEUE_H