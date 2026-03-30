#ifndef AISF_TRACE_API_LOGS_SEVERITY_H
#define AISF_TRACE_API_LOGS_SEVERITY_H

#include <cstdint>
#include <string>

namespace aisf_trace {
namespace api {
namespace logs {

/// Severity - Log severity levels
/// These correspond to the OpenTelemetry severity levels
enum class Severity : int8_t {
    kInvalid = 0,
    kTrace = 1,
    kTrace2 = 2,
    kTrace3 = 3,
    kTrace4 = 4,
    kDebug = 5,
    kDebug2 = 6,
    kDebug3 = 7,
    kDebug4 = 8,
    kInfo = 9,
    kInfo2 = 10,
    kInfo3 = 11,
    kInfo4 = 12,
    kWarn = 13,
    kWarn2 = 14,
    kWarn3 = 15,
    kWarn4 = 16,
    kError = 17,
    kError2 = 18,
    kError3 = 19,
    kError4 = 20,
    kFatal = 21,
    kFatal2 = 22,
    kFatal3 = 23,
    kFatal4 = 24
};

/// Convert severity to string
inline const char* SeverityToString(Severity severity) {
    switch (severity) {
        case Severity::kTrace:
        case Severity::kTrace2:
        case Severity::kTrace3:
        case Severity::kTrace4:
            return "TRACE";
        case Severity::kDebug:
        case Severity::kDebug2:
        case Severity::kDebug3:
        case Severity::kDebug4:
            return "DEBUG";
        case Severity::kInfo:
        case Severity::kInfo2:
        case Severity::kInfo3:
        case Severity::kInfo4:
            return "INFO";
        case Severity::kWarn:
        case Severity::kWarn2:
        case Severity::kWarn3:
        case Severity::kWarn4:
            return "WARN";
        case Severity::kError:
        case Severity::kError2:
        case Severity::kError3:
        case Severity::kError4:
            return "ERROR";
        case Severity::kFatal:
        case Severity::kFatal2:
        case Severity::kFatal3:
        case Severity::kFatal4:
            return "FATAL";
        default:
            return "INVALID";
    }
}

/// Convert severity to short string
inline const char* SeverityToShortString(Severity severity) {
    switch (severity) {
        case Severity::kTrace:
        case Severity::kTrace2:
        case Severity::kTrace3:
        case Severity::kTrace4:
            return "TRACE";
        case Severity::kDebug:
        case Severity::kDebug2:
        case Severity::kDebug3:
        case Severity::kDebug4:
            return "DEBUG";
        case Severity::kInfo:
        case Severity::kInfo2:
        case Severity::kInfo3:
        case Severity::kInfo4:
            return "INFO";
        case Severity::kWarn:
        case Severity::kWarn2:
        case Severity::kWarn3:
        case Severity::kWarn4:
            return "WARN";
        case Severity::kError:
        case Severity::kError2:
        case Severity::kError3:
        case Severity::kError4:
            return "ERROR";
        case Severity::kFatal:
        case Severity::kFatal2:
        case Severity::kFatal3:
        case Severity::kFatal4:
            return "FATAL";
        default:
            return "INVALID";
    }
}

/// Helper constants for common severity levels
namespace severity {
constexpr Severity Invalid = Severity::kInvalid;
constexpr Severity Trace = Severity::kTrace;
constexpr Severity Debug = Severity::kDebug;
constexpr Severity Info = Severity::kInfo;
constexpr Severity Warn = Severity::kWarn;
constexpr Severity Error = Severity::kError;
constexpr Severity Fatal = Severity::kFatal;
}  // namespace severity

}  // namespace logs
}  // namespace api
}  // namespace aisf_trace

#endif  // AISF_TRACE_API_LOGS_SEVERITY_H