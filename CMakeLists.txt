cmake_minimum_required(VERSION 3.5)

project(aisf_trace
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "AISF Tracer - OpenTelemetry C++ SDK"
)

# C++11 standard required for broad compatibility
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
option(AISF_TRACE_BUILD_TESTS "Build unit tests" ON)
option(AISF_TRACE_BUILD_EXAMPLES "Build example programs" ON)
option(AISF_TRACE_WITH_OTLP_HTTP "Enable OTLP HTTP exporter" ON)
option(AISF_TRACE_WITH_OTLP_GRPC "Enable OTLP gRPC exporter" OFF)

# Output directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find required dependencies
find_package(Threads REQUIRED)

# Protobuf
find_package(Protobuf 3.7 QUIET)
if(NOT Protobuf_FOUND)
    message(STATUS "Protobuf not found, will attempt to find protoc for generation")
endif()

# libcurl for HTTP exporter
if(AISF_TRACE_WITH_OTLP_HTTP)
    find_package(CURL QUIET)
    if(NOT CURL_FOUND)
        message(WARNING "libcurl not found. OTLP HTTP exporter will be disabled.")
        set(AISF_TRACE_WITH_OTLP_HTTP OFF)
    endif()
endif()

# gRPC (optional)
if(AISF_TRACE_WITH_OTLP_GRPC)
    find_package(gRPC QUIET)
    if(NOT gRPC_FOUND)
        message(WARNING "gRPC not found. OTLP gRPC exporter will be disabled.")
        set(AISF_TRACE_WITH_OTLP_GRPC OFF)
    endif()
endif()

# Google Test (optional, for tests)
if(AISF_TRACE_BUILD_TESTS)
    # First try find_package
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        # Try to find GTest manually at common locations
        find_path(GTEST_INCLUDE_DIRS gtest/gtest.h
            PATHS /usr/include /usr/local/include /usr/src/gtest/include)
        find_library(GTEST_LIBRARY NAMES gtest libgtest
            PATHS /usr/lib /usr/local/lib /usr/src/gtest/lib)
        find_library(GTEST_MAIN_LIBRARY NAMES gtest_main libgtest_main
            PATHS /usr/lib /usr/local/lib /usr/src/gtest/lib)

        if(GTEST_INCLUDE_DIRS AND GTEST_LIBRARY AND GTEST_MAIN_LIBRARY)
            set(GTest_FOUND TRUE)
            message(STATUS "Found GTest manually: ${GTEST_INCLUDE_DIRS}, ${GTEST_LIBRARY}")
        else()
            message(WARNING "GTest not found. Tests will not be built.")
        endif()
    endif()
endif()

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /WX-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror=return-type)
endif()

# Define source files
set(AISF_TRACE_COMMON_SOURCES
    src/common/timestamp.cc
    src/common/attribute.cc
    src/common/platform.cc
    src/exporters/otlp/trace_id.cc
    src/exporters/otlp/span_id.cc
)

set(AISF_TRACE_COMMON_HEADERS
    include/aisf_trace/version.h
    include/aisf_trace/common/timestamp.h
    include/aisf_trace/common/attribute.h
    include/aisf_trace/common/platform.h
    include/aisf_trace/common/spin_lock_mutex.h
    include/aisf_trace/common/circular_buffer.h
    include/aisf_trace/common/key_value_iterable.h
    include/aisf_trace/common/nostd.h
)

set(AISF_TRACE_API_HEADERS
    include/aisf_trace/api/context.h
    include/aisf_trace/api/trace/trace_id.h
    include/aisf_trace/api/trace/span_id.h
    include/aisf_trace/api/trace/trace_flags.h
    include/aisf_trace/api/trace/trace_state.h
    include/aisf_trace/api/trace/span_context.h
    include/aisf_trace/api/trace/span.h
    include/aisf_trace/api/trace/tracer.h
    include/aisf_trace/api/trace/tracer_provider.h
    include/aisf_trace/api/trace/start_span_options.h
    include/aisf_trace/api/trace/end_span_options.h
    include/aisf_trace/api/trace/status_code.h
    include/aisf_trace/api/trace/noop_tracer.h
    include/aisf_trace/api/metrics/meter_provider.h
    include/aisf_trace/api/metrics/meter.h
    include/aisf_trace/api/metrics/counter.h
    include/aisf_trace/api/metrics/gauge.h
    include/aisf_trace/api/metrics/histogram.h
    include/aisf_trace/api/metrics/up_down_counter.h
    include/aisf_trace/api/metrics/noop_meter.h
    include/aisf_trace/api/logs/logger_provider.h
    include/aisf_trace/api/logs/logger.h
    include/aisf_trace/api/logs/log_record.h
    include/aisf_trace/api/logs/severity.h
    include/aisf_trace/api/logs/noop_logger.h
)

set(AISF_TRACE_SDK_SOURCES
    src/sdk/resource.cc
    src/sdk/trace/tracer_provider.cc
    src/sdk/trace/tracer.cc
    src/sdk/trace/span.cc
    src/sdk/trace/processor.cc
    src/sdk/trace/batch_span_processor.cc
    src/sdk/trace/simple_span_processor.cc
    src/sdk/trace/exporter.cc
    src/sdk/trace/sampler.cc
    src/sdk/metrics/meter_provider.cc
    src/sdk/metrics/meter.cc
    src/sdk/metrics/instrument.cc
    src/sdk/metrics/reader.cc
    src/sdk/metrics/exporter.cc
    src/sdk/logs/logger_provider.cc
    src/sdk/logs/logger.cc
    src/sdk/logs/processor.cc
    src/sdk/logs/exporter.cc
)

set(AISF_TRACE_SDK_HEADERS
    include/aisf_trace/sdk/resource.h
    include/aisf_trace/sdk/trace/tracer_provider.h
    include/aisf_trace/sdk/trace/tracer.h
    include/aisf_trace/sdk/trace/span.h
    include/aisf_trace/sdk/trace/processor.h
    include/aisf_trace/sdk/trace/batch_span_processor.h
    include/aisf_trace/sdk/trace/simple_span_processor.h
    include/aisf_trace/sdk/trace/exporter.h
    include/aisf_trace/sdk/trace/sampler.h
    include/aisf_trace/sdk/trace/recordable.h
    include/aisf_trace/sdk/metrics/meter_provider.h
    include/aisf_trace/sdk/metrics/meter.h
    include/aisf_trace/sdk/metrics/instrument.h
    include/aisf_trace/sdk/metrics/reader.h
    include/aisf_trace/sdk/metrics/exporter.h
    include/aisf_trace/sdk/logs/logger_provider.h
    include/aisf_trace/sdk/logs/logger.h
    include/aisf_trace/sdk/logs/processor.h
    include/aisf_trace/sdk/logs/exporter.h
)

set(AISF_TRACE_PROPAGATION_SOURCES
    src/propagation/context.cc
    src/propagation/w3c_trace_context.cc
    src/propagation/baggage_propagator.cc
    src/propagation/http_trace_context.cc
)

set(AISF_TRACE_PROPAGATION_HEADERS
    include/aisf_trace/propagation/text_map_propagator.h
    include/aisf_trace/propagation/w3c_trace_context.h
    include/aisf_trace/propagation/baggage_propagator.h
    include/aisf_trace/propagation/http_trace_context.h
)

# Main library
add_library(aisf_trace SHARED
    ${AISF_TRACE_COMMON_SOURCES}
    ${AISF_TRACE_SDK_SOURCES}
    ${AISF_TRACE_PROPAGATION_SOURCES}
)

target_include_directories(aisf_trace
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(aisf_trace
    PUBLIC
        Threads::Threads
)

# OTLP HTTP Exporter
if(AISF_TRACE_WITH_OTLP_HTTP)
    set(AISF_TRACE_OTLP_HTTP_SOURCES
        src/exporters/otlp/otlp_http_exporter.cc
        src/exporters/otlp/otlp_http_client.cc
        src/exporters/otlp/recordable.cc
    )

    set(AISF_TRACE_OTLP_HTTP_HEADERS
        include/aisf_trace/exporters/otlp/otlp_http_exporter.h
        include/aisf_trace/exporters/otlp/otlp_http_client.h
        include/aisf_trace/exporters/otlp/recordable.h
        include/aisf_trace/exporters/otlp/otlp_http_metric_exporter.h
        include/aisf_trace/exporters/otlp/otlp_http_log_exporter.h
    )

    target_sources(aisf_trace PRIVATE
        ${AISF_TRACE_OTLP_HTTP_SOURCES}
    )

    target_include_directories(aisf_trace PRIVATE
        ${CURL_INCLUDE_DIRS}
    )

    target_link_libraries(aisf_trace PRIVATE
        ${CURL_LIBRARIES}
    )

    if(Protobuf_FOUND)
        target_include_directories(aisf_trace PRIVATE
            ${Protobuf_INCLUDE_DIRS}
        )
        target_link_libraries(aisf_trace PRIVATE
            ${Protobuf_LIBRARIES}
        )
    endif()

    target_compile_definitions(aisf_trace PRIVATE
        AISF_TRACE_WITH_OTLP_HTTP=1
    )
endif()

# OTLP gRPC Exporter (optional)
if(AISF_TRACE_WITH_OTLP_GRPC)
    set(AISF_TRACE_OTLP_GRPC_SOURCES
        src/exporters/otlp/otlp_grpc_exporter.cc
        src/exporters/otlp/otlp_grpc_client.cc
    )

    set(AISF_TRACE_OTLP_GRPC_HEADERS
        include/aisf_trace/exporters/otlp/otlp_grpc_exporter.h
        include/aisf_trace/exporters/otlp/otlp_grpc_client.h
    )

    target_sources(aisf_trace PRIVATE
        ${AISF_TRACE_OTLP_GRPC_SOURCES}
    )

    target_link_libraries(aisf_trace PRIVATE
        gRPC::grpc++
        gRPC::grpc++_reflection
    )

    target_compile_definitions(aisf_trace PRIVATE
        AISF_TRACE_WITH_OTLP_GRPC=1
    )
endif()

# Set library properties
set_target_properties(aisf_trace PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    PUBLIC_HEADER "${AISF_TRACE_COMMON_HEADERS};${AISF_TRACE_API_HEADERS};${AISF_TRACE_SDK_HEADERS};${AISF_TRACE_PROPAGATION_HEADERS}"
)

# Examples
if(AISF_TRACE_BUILD_EXAMPLES)
    add_executable(trace_example examples/trace_example.cc)
    target_link_libraries(trace_example PRIVATE aisf_trace)

    add_executable(metrics_example examples/metrics_example.cc)
    target_link_libraries(metrics_example PRIVATE aisf_trace)

    add_executable(logs_example examples/logs_example.cc)
    target_link_libraries(logs_example PRIVATE aisf_trace)

    add_executable(full_integration_example examples/full_integration_example.cc)
    target_link_libraries(full_integration_example PRIVATE aisf_trace)

    # Add demo subdirectory
    add_subdirectory(demo)
endif()

# Tests
if(AISF_TRACE_BUILD_TESTS AND GTest_FOUND)
    enable_testing()

    if(GTest_FOUND AND NOT TARGET GTest::GTest)
        add_library(gtest STATIC IMPORTED)
        set_target_properties(gtest PROPERTIES
            IMPORTED_LOCATION "${GTEST_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${GTEST_INCLUDE_DIRS}"
        )
        add_library(gtest_main STATIC IMPORTED)
        set_target_properties(gtest_main PROPERTIES
            IMPORTED_LOCATION "${GTEST_MAIN_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${GTEST_INCLUDE_DIRS}"
        )
    endif()

    add_executable(trace_test tests/unit/trace_test.cc)
    if(TARGET GTest::GTest)
        target_link_libraries(trace_test PRIVATE aisf_trace GTest::GTest GTest::Main)
    else()
        target_link_libraries(trace_test PRIVATE aisf_trace gtest gtest_main pthread)
    endif()
    add_test(NAME trace_test COMMAND trace_test)

    add_executable(metrics_test tests/unit/metrics_test.cc)
    if(TARGET GTest::GTest)
        target_link_libraries(metrics_test PRIVATE aisf_trace GTest::GTest GTest::Main)
    else()
        target_link_libraries(metrics_test PRIVATE aisf_trace gtest gtest_main pthread)
    endif()
    add_test(NAME metrics_test COMMAND metrics_test)

    add_executable(logs_test tests/unit/logs_test.cc)
    if(TARGET GTest::GTest)
        target_link_libraries(logs_test PRIVATE aisf_trace GTest::GTest GTest::Main)
    else()
        target_link_libraries(logs_test PRIVATE aisf_trace gtest gtest_main pthread)
    endif()
    add_test(NAME logs_test COMMAND logs_test)

    add_executable(propagation_test tests/unit/propagation_test.cc)
    if(TARGET GTest::GTest)
        target_link_libraries(propagation_test PRIVATE aisf_trace GTest::GTest GTest::Main)
    else()
        target_link_libraries(propagation_test PRIVATE aisf_trace gtest gtest_main pthread)
    endif()
    add_test(NAME propagation_test COMMAND propagation_test)

    if(AISF_TRACE_WITH_OTLP_HTTP)
        add_executable(otlp_export_test tests/integration/otlp_export_test.cc)
        target_link_libraries(otlp_export_test PRIVATE aisf_trace GTest::GTest GTest::Main)
        add_test(NAME otlp_export_test COMMAND otlp_export_test)
    endif()
endif()

# Installation
include(GNUInstallDirs)

install(TARGETS aisf_trace
    EXPORT aisf_traceTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/aisf_trace
)

install(DIRECTORY include/aisf_trace
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# Export configuration
install(EXPORT aisf_traceTargets
    FILE aisf_traceTargets.cmake
    NAMESPACE aisf_trace::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aisf_trace
)

# Package configuration
include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/aisf_traceConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/aisf_traceConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aisf_trace
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/aisf_traceConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/aisf_traceConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/aisf_traceConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aisf_trace
)

# Summary
message(STATUS "")
message(STATUS "AISF Tracer Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  OTLP HTTP Exporter: ${AISF_TRACE_WITH_OTLP_HTTP}")
message(STATUS "  OTLP gRPC Exporter: ${AISF_TRACE_WITH_OTLP_GRPC}")
message(STATUS "  Build Tests: ${AISF_TRACE_BUILD_TESTS}")
message(STATUS "  Build Examples: ${AISF_TRACE_BUILD_EXAMPLES}")
message(STATUS "")