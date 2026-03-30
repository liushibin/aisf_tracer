#ifndef AISF_TRACE_VERSION_H
#define AISF_TRACE_VERSION_H

#define AISF_TRACE_VERSION_MAJOR 1
#define AISF_TRACE_VERSION_MINOR 0
#define AISF_TRACE_VERSION_PATCH 0

#define AISF_TRACE_VERSION_STRING "1.0.0"

namespace aisf_trace {

/// Returns the major version number.
inline int VersionMajor() { return AISF_TRACE_VERSION_MAJOR; }

/// Returns the minor version number.
inline int VersionMinor() { return AISF_TRACE_VERSION_MINOR; }

/// Returns the patch version number.
inline int VersionPatch() { return AISF_TRACE_VERSION_PATCH; }

/// Returns the full version string.
inline const char* VersionString() { return AISF_TRACE_VERSION_STRING; }

}  // namespace aisf_trace

#endif  // AISF_TRACE_VERSION_H