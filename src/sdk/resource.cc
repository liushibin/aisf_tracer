#include "aisf_trace/sdk/resource.h"
#include "aisf_trace/common/platform.h"

#include <cstdlib>
#include <sstream>
#include <unistd.h>

#ifdef AISF_TRACE_PLATFORM_LINUX
#include <sys/utsname.h>
#endif

namespace aisf_trace {
namespace sdk {

Resource Resource::FromEnvironment() {
    Resource resource;

    // Parse OTEL_RESOURCE_ATTRIBUTES
    const char* env_attrs = std::getenv("OTEL_RESOURCE_ATTRIBUTES");
    if (env_attrs != nullptr) {
        std::string attrs_str(env_attrs);
        std::stringstream ss(attrs_str);
        std::string token;

        while (std::getline(ss, token, ',')) {
            size_t eq_pos = token.find('=');
            if (eq_pos != std::string::npos) {
                std::string key = token.substr(0, eq_pos);
                std::string value = token.substr(eq_pos + 1);
                // Trim whitespace
                size_t start = key.find_first_not_of(" \t");
                size_t end = key.find_last_not_of(" \t");
                if (start != std::string::npos && end != std::string::npos) {
                    key = key.substr(start, end - start + 1);
                }
                start = value.find_first_not_of(" \t");
                end = value.find_last_not_of(" \t");
                if (start != std::string::npos && end != std::string::npos) {
                    value = value.substr(start, end - start + 1);
                }
                resource.SetAttribute(key, common::AttributeValue(value));
            }
        }
    }

    // Parse OTEL_SERVICE_NAME
    const char* service_name = std::getenv("OTEL_SERVICE_NAME");
    if (service_name != nullptr) {
        resource.SetAttribute(kServiceName, common::AttributeValue(std::string(service_name)));
    }

    return resource;
}

Resource Resource::Detect() {
    Resource resource = CreateDefault();

    // Detect host name
    char hostname[256] = {0};
    if (common::GetHostName(hostname, sizeof(hostname))) {
        resource.SetAttribute(kHostName, common::AttributeValue(std::string(hostname)));
    }

    // Detect process ID
    resource.SetAttribute(kProcessId, common::AttributeValue(static_cast<int64_t>(common::GetCurrentProcessId())));

    // Merge with environment
    resource = resource.Merge(FromEnvironment());

    return resource;
}

Resource HostResourceDetector::Detect() {
    Resource resource;

    char hostname[256] = {0};
    if (common::GetHostName(hostname, sizeof(hostname))) {
        resource.SetAttribute(Resource::kHostName, common::AttributeValue(std::string(hostname)));
    }

#ifdef AISF_TRACE_PLATFORM_LINUX
    struct utsname uts;
    if (uname(&uts) == 0) {
        resource.SetAttribute("host.arch", common::AttributeValue(std::string(uts.machine)));
    }
#endif

    return resource;
}

Resource ProcessResourceDetector::Detect() {
    Resource resource;

    resource.SetAttribute(Resource::kProcessId,
                          common::AttributeValue(static_cast<int64_t>(common::GetCurrentProcessId())));

    return resource;
}

}  // namespace sdk
}  // namespace aisf_trace