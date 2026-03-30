# AISF Tracer Demo CMakeLists.txt
# Builds all demo executables

cmake_minimum_required(VERSION 3.5)

# Demo project
project(aisf_trace_demo
    VERSION 1.0.0
    LANGUAGES CXX
    DESCRIPTION "AISF Tracer Demo Programs"
)

# C++11 standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output to same directory as main project examples
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Common sources
set(DEMO_COMMON_SOURCES
    common/tracer_init.cpp
    common/message_queue.cpp
)

# Demo executables

# Scenario 1: Same Thread Demo
add_executable(same_thread_demo
    scenario1_same_thread/same_thread_demo.cpp
    ${DEMO_COMMON_SOURCES}
)
target_link_libraries(same_thread_demo PRIVATE aisf_trace)

# Scenario 2: Cross Thread Demo
add_executable(cross_thread_demo
    scenario2_cross_thread/cross_thread_demo.cpp
    ${DEMO_COMMON_SOURCES}
)
target_link_libraries(cross_thread_demo PRIVATE aisf_trace)

# Scenario 3: Cross Process Demo - Producer
add_executable(producer_process
    scenario3_cross_process/producer_process.cpp
    ${DEMO_COMMON_SOURCES}
)
target_link_libraries(producer_process PRIVATE aisf_trace)

# Scenario 3: Cross Process Demo - Consumer
add_executable(consumer_process
    scenario3_cross_process/consumer_process.cpp
    ${DEMO_COMMON_SOURCES}
)
target_link_libraries(consumer_process PRIVATE aisf_trace)

# Scenario 4: Full System Demo - Order Service
add_executable(order_service
    full_system/order_service.cpp
    ${DEMO_COMMON_SOURCES}
)
target_link_libraries(order_service PRIVATE aisf_trace)

# Scenario 4: Full System Demo - Payment Service
add_executable(payment_service
    full_system/payment_service.cpp
    ${DEMO_COMMON_SOURCES}
)
target_link_libraries(payment_service PRIVATE aisf_trace)

# Scenario 4: Full System Demo - Inventory Service
add_executable(inventory_service
    full_system/inventory_service.cpp
    ${DEMO_COMMON_SOURCES}
)
target_link_libraries(inventory_service PRIVATE aisf_trace)

# Summary message
message(STATUS "")
message(STATUS "Demo executables:")
message(STATUS "  - same_thread_demo    (Scenario 1)")
message(STATUS "  - cross_thread_demo   (Scenario 2)")
message(STATUS "  - producer_process    (Scenario 3 - Producer)")
message(STATUS "  - consumer_process    (Scenario 3 - Consumer)")
message(STATUS "  - order_service       (Scenario 4)")
message(STATUS "  - payment_service     (Scenario 4)")
message(STATUS "  - inventory_service   (Scenario 4)")
message(STATUS "")