// Common utilities for AISF Tracer demos
// message_queue.cpp - Simple file-based message queue implementation

#include "message_queue.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <thread>
#include <sys/stat.h>
#include <unistd.h>

namespace demo {

// Helper to create directory if it doesn't exist
static void EnsureDirectoryExists(const std::string& path) {
    mkdir(path.c_str(), 0755);
}

// Helper to check if file exists
static bool FileExists(const std::string& path) {
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}

// Helper to read file contents
static std::string ReadFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Helper to write file contents
static void WriteFile(const std::string& path, const std::string& content) {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "[MessageQueue] Error: Cannot write to " << path << std::endl;
        return;
    }
    file << content;
    file.close();
}

// Helper to delete file
static void DeleteFile(const std::string& path) {
    unlink(path.c_str());
}

MessageQueue::MessageQueue(const std::string& queue_name, bool clear_on_start)
    : sequence_(0) {

    // Create queue directory
    queue_dir_ = "/tmp/aisf_trace_demo_queues";
    EnsureDirectoryExists(queue_dir_);

    // Create queue path
    queue_path_ = queue_dir_ + "/" + queue_name;

    // Clear any existing messages only if requested (sender should clear, receiver should not)
    if (clear_on_start) {
        Clear();
    }

    std::cout << "[MessageQueue] Created queue: " << queue_path_ << std::endl;
}

MessageQueue::~MessageQueue() {
    // Don't clear queue on destruction - allow messages to persist
    // for other processes to consume
}

void MessageQueue::Send(const Message& msg) {
    // Generate unique message filename
    std::string msg_path = queue_path_ + "_" + std::to_string(++sequence_) + ".msg";

    // Serialize message
    std::ostringstream content;

    // Format: body line, then headers prefixed with "header:"
    content << msg.body << "\n";

    for (const auto& header : msg.trace_headers) {
        content << "header:" << header.first << ":" << header.second << "\n";
    }

    WriteFile(msg_path, content.str());

    std::cout << "[MessageQueue] Sent message #" << sequence_ << " to " << msg_path << std::endl;
}

Message MessageQueue::Receive() {
    // Wait for a message to appear
    while (!HasMessage()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Find the oldest message file
    std::string msg_path = "";
    int oldest_seq = -1;

    // List files in queue directory
    for (int i = 1; i <= sequence_ + 1000; ++i) {
        std::string candidate = queue_path_ + "_" + std::to_string(i) + ".msg";
        if (FileExists(candidate)) {
            if (oldest_seq == -1 || i < oldest_seq) {
                oldest_seq = i;
                msg_path = candidate;
            }
        }
    }

    if (msg_path.empty() || oldest_seq == -1) {
        std::cerr << "[MessageQueue] Error: No message found" << std::endl;
        return Message();
    }

    // Read and parse message
    std::string content = ReadFile(msg_path);
    Message msg;

    std::istringstream stream(content);
    std::string line;

    // First line is body
    if (std::getline(stream, line)) {
        msg.body = line;
    }

    // Remaining lines are headers
    while (std::getline(stream, line)) {
        if (line.substr(0, 7) == "header:") {
            // Parse header format: header:key:value
            size_t first_colon = line.find(':', 7);
            if (first_colon != std::string::npos) {
                std::string key = line.substr(7, first_colon - 7);
                std::string value = line.substr(first_colon + 1);
                msg.trace_headers[key] = value;
            }
        }
    }

    // Delete the message file (consume it)
    DeleteFile(msg_path);

    std::cout << "[MessageQueue] Received message #" << oldest_seq << std::endl;
    std::cout << "[MessageQueue] Body: " << msg.body << std::endl;
    std::cout << "[MessageQueue] Headers count: " << msg.trace_headers.size() << std::endl;

    return msg;
}

bool MessageQueue::HasMessage() {
    // Check if any message file exists
    for (int i = 1; i <= sequence_ + 1000; ++i) {
        std::string candidate = queue_path_ + "_" + std::to_string(i) + ".msg";
        if (FileExists(candidate)) {
            return true;
        }
    }
    return false;
}

void MessageQueue::Clear() {
    // Delete all message files for this queue
    for (int i = 1; i <= sequence_ + 10000; ++i) {
        std::string candidate = queue_path_ + "_" + std::to_string(i) + ".msg";
        if (FileExists(candidate)) {
            DeleteFile(candidate);
        }
    }
    sequence_ = 0;
}

}  // namespace demo