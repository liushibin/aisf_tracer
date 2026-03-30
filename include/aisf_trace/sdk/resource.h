#ifndef AISF_TRACE_SDK_RESOURCE_H
#define AISF_TRACE_SDK_RESOURCE_H

#include <map>
#include <string>

#include "aisf_trace/common/attribute.h"
#include "aisf_trace/common/nostd.h"

namespace aisf_trace {
namespace sdk {

/// Resource - Describes the entity producing telemetry
/// Resources contain attributes that describe the service, host, process, etc.
class Resource {
public:
    /// Default constructor
    Resource() = default;

    /// Construct with attributes
    explicit Resource(const common::AttributeMap& attributes)
        : attributes_(attributes) {}

    /// Get the attributes
    const common::AttributeMap& GetAttributes() const {
        return attributes_;
    }

    /// Set an attribute
    /// @param key The attribute key
    /// @param value The attribute value
    void SetAttribute(const std::string& key, const common::AttributeValue& value) {
        attributes_[key] = value;
    }

    /// Get an attribute
    /// @param key The attribute key
    /// @param value Output parameter for the value
    /// @return true if the attribute exists
    bool GetAttribute(const std::string& key, common::AttributeValue* value) const {
        auto it = attributes_.find(key);
        if (it != attributes_.end()) {
            if (value != nullptr) {
                *value = it->second;
            }
            return true;
        }
        return false;
    }

    /// Merge two resources (other takes precedence)
    /// @param other The resource to merge
    /// @return A new resource with merged attributes
    Resource Merge(const Resource& other) const {
        Resource result = *this;
        for (const auto& kv : other.attributes_) {
            result.attributes_[kv.first] = kv.second;
        }
        return result;
    }

    /// Resource attribute keys
    static constexpr const char* kServiceName = "service.name";
    static constexpr const char* kServiceVersion = "service.version";
    static constexpr const char* kServiceInstanceId = "service.instance.id";
    static constexpr const char* kServiceNamespace = "service.namespace";
    static constexpr const char* kDeploymentEnvironment = "deployment.environment";
    static constexpr const char* kHostName = "host.name";
    static constexpr const char* kHostId = "host.id";
    static constexpr const char* kHostType = "host.type";
    static constexpr const char* kProcessId = "process.pid";
    static constexpr const char* kProcessExecutableName = "process.executable.name";
    static constexpr const char* kProcessCommand = "process.command";
    static constexpr const char* kProcessCommandArgs = "process.command_args";
    static constexpr const char* kProcessOwner = "process.owner";
    static constexpr const char* kTelemetrySdkName = "telemetry.sdk.name";
    static constexpr const char* kTelemetrySdkLanguage = "telemetry.sdk.language";
    static constexpr const char* kTelemetrySdkVersion = "telemetry.sdk.version";

    /// Create the default resource with SDK information
    /// @return A resource with default attributes
    static Resource CreateDefault() {
        Resource resource;
        resource.SetAttribute(kTelemetrySdkName, common::AttributeValue("aisf-trace"));
        resource.SetAttribute(kTelemetrySdkLanguage, common::AttributeValue("cpp"));
        resource.SetAttribute(kTelemetrySdkVersion, common::AttributeValue("1.0.0"));
        return resource;
    }

    /// Create a resource from environment variables
    /// Recognizes OTEL_RESOURCE_ATTRIBUTES and OTEL_SERVICE_NAME
    /// @return A resource with attributes from environment
    static Resource FromEnvironment();

    /// Detect resource attributes from the environment
    /// Includes host name, process info, etc.
    /// @return A resource with detected attributes
    static Resource Detect();

    /// Create a service resource
    /// @param name The service name
    /// @param version The service version (optional)
    /// @return A resource with service attributes
    static Resource CreateServiceResource(const std::string& name,
                                          const std::string& version = "") {
        Resource resource = CreateDefault();
        resource.SetAttribute(kServiceName, common::AttributeValue(name));
        if (!version.empty()) {
            resource.SetAttribute(kServiceVersion, common::AttributeValue(version));
        }
        return resource;
    }

private:
    common::AttributeMap attributes_;
};

/// ResourceDetector - Interface for detecting resource attributes
class ResourceDetector {
public:
    virtual ~ResourceDetector() = default;

    /// Detect resource attributes
    /// @return The detected resource
    virtual Resource Detect() = 0;
};

/// HostResourceDetector - Detects host-related attributes
class HostResourceDetector : public ResourceDetector {
public:
    Resource Detect() override;
};

/// ProcessResourceDetector - Detects process-related attributes
class ProcessResourceDetector : public ResourceDetector {
public:
    Resource Detect() override;
};

}  // namespace sdk
}  // namespace aisf_trace

#endif  // AISF_TRACE_SDK_RESOURCE_H