#ifndef AISF_TRACE_API_TRACE_STATUS_CODE_H
#define AISF_TRACE_API_TRACE_STATUS_CODE_H

#include <string>

namespace aisf_trace {
namespace api {
namespace trace {

/// StatusCode - Represents the status of a Span
/// The status code provides application-level information about the outcome of the operation
enum class StatusCode {
    /// The default status
    kUnset = 0,

    /// The operation completed successfully
    kOk = 1,

    /// The operation contains an error
    kError = 2
};

/// Convert StatusCode to string representation
inline const char* StatusCodeToString(StatusCode code) {
    switch (code) {
        case StatusCode::kUnset:
            return "Unset";
        case StatusCode::kOk:
            return "Ok";
        case StatusCode::kError:
            return "Error";
        default:
            return "Unknown";
    }
}

/// Status - Combines StatusCode with an optional description
class Status {
public:
    /// Default constructor creates an Unset status
    Status() : code_(StatusCode::kUnset), description_() {}

    /// Construct with a status code
    explicit Status(StatusCode code) : code_(code), description_() {}

    /// Construct with a status code and description
    Status(StatusCode code, const std::string& description)
        : code_(code), description_(description) {}

    /// Get the status code
    StatusCode Code() const { return code_; }

    /// Get the description
    const std::string& Description() const { return description_; }

    /// Check if status is Ok
    bool IsOk() const { return code_ == StatusCode::kOk; }

    /// Check if status is Error
    bool IsError() const { return code_ == StatusCode::kError; }

    /// Check if status is Unset
    bool IsUnset() const { return code_ == StatusCode::kUnset; }

    /// Convert to string
    std::string ToString() const {
        std::string result = StatusCodeToString(code_);
        if (!description_.empty()) {
            result += " (";
            result += description_;
            result += ")";
        }
        return result;
    }

    /// Comparison operators
    bool operator==(const Status& other) const {
        return code_ == other.code_ && description_ == other.description_;
    }

    bool operator!=(const Status& other) const {
        return !(*this == other);
    }

    /// Static factory methods
    static Status Ok() { return Status(StatusCode::kOk); }
    static Status Ok(const std::string& description) { return Status(StatusCode::kOk, description); }
    static Status Error(const std::string& description = "") {
        return Status(StatusCode::kError, description);
    }
    static Status Unset() { return Status(StatusCode::kUnset); }

private:
    StatusCode code_;
    std::string description_;
};

}  // namespace trace
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_TRACE_STATUS_CODE_H