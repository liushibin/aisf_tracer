#include "aisf_trace/common/platform.h"

#include <cstring>
#include <fstream>
#include <random>
#include <sstream>

#ifdef AISF_TRACE_PLATFORM_LINUX
#include <pthread.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <unistd.h>
#endif

#ifdef AISF_TRACE_PLATFORM_MACOS
#include <pthread.h>
#include <sys/sysctl.h>
#include <unistd.h>
#endif

#ifdef AISF_TRACE_PLATFORM_WINDOWS
#include <process.h>
#include <windows.h>
#endif

namespace aisf_trace {
namespace common {

unsigned long GetCurrentThreadId() {
#ifdef AISF_TRACE_PLATFORM_LINUX
    return static_cast<unsigned long>(syscall(SYS_gettid));
#elif defined(AISF_TRACE_PLATFORM_MACOS)
    uint64_t tid;
    pthread_threadid_np(nullptr, &tid);
    return static_cast<unsigned long>(tid);
#elif defined(AISF_TRACE_PLATFORM_WINDOWS)
    return static_cast<unsigned long>(GetCurrentThreadId());
#else
    return 0;
#endif
}

unsigned long GetCurrentProcessId() {
#ifdef AISF_TRACE_PLATFORM_WINDOWS
    return static_cast<unsigned long>(_getpid());
#else
    return static_cast<unsigned long>(getpid());
#endif
}

bool GetHostName(char* buffer, size_t size) {
    if (buffer == nullptr || size == 0) {
        return false;
    }

#ifdef AISF_TRACE_PLATFORM_WINDOWS
    DWORD dwSize = static_cast<DWORD>(size);
    if (!GetComputerNameA(buffer, &dwSize)) {
        buffer[0] = '\0';
        return false;
    }
#else
    if (gethostname(buffer, size) != 0) {
        buffer[0] = '\0';
        return false;
    }
#endif

    return true;
}

// Random number generator implementation
namespace {

std::random_device& GetRandomDevice() {
    static std::random_device device;
    return device;
}

std::mt19937_64& GetRandomEngine() {
    static std::mt19937_64 engine(GetRandomDevice()());
    return engine;
}

}  // namespace

uint64_t Random::GenerateUInt64() {
    std::mt19937_64& engine = GetRandomEngine();
    return engine();
}

void Random::GenerateBytes(uint8_t* buffer, size_t size) {
    if (buffer == nullptr || size == 0) {
        return;
    }

    std::mt19937_64& engine = GetRandomEngine();
    std::uniform_int_distribution<uint64_t> dist;

    size_t i = 0;
    while (i + 8 <= size) {
        uint64_t value = dist(engine);
        std::memcpy(buffer + i, &value, 8);
        i += 8;
    }

    if (i < size) {
        uint64_t value = dist(engine);
        std::memcpy(buffer + i, &value, size - i);
    }
}

}  // namespace common
}  // namespace aisf_trace