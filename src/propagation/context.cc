#include "aisf_trace/api/context.h"
#include "aisf_trace/common/platform.h"

#include <stack>

namespace aisf_trace {
namespace context {

// Thread-local stack of contexts
namespace {
std::stack<Context>& GetContextStack() {
    static AISF_TRACE_THREAD_LOCAL std::stack<Context> stack;
    return stack;
}

// Initialize with empty context at bottom of stack
struct ContextStackInitializer {
    ContextStackInitializer() {
        GetContextStack().push(Context());
    }
};

static AISF_TRACE_THREAD_LOCAL ContextStackInitializer initializer;
}

const std::string Context::kSpanKey = "span";

Context Context::GetCurrent() {
    auto& stack = GetContextStack();
    if (stack.empty()) {
        return Context();
    }
    return stack.top();
}

void Context::SetCurrent(const Context& context) {
    auto& stack = GetContextStack();
    if (stack.empty()) {
        stack.push(context);
    } else {
        stack.top() = context;
    }
}

int Context::Attach(const Context& context) {
    auto& stack = GetContextStack();
    stack.push(context);
    return static_cast<int>(stack.size() - 1);
}

void Context::Detach(int token) {
    auto& stack = GetContextStack();
    while (stack.size() > static_cast<size_t>(token)) {
        stack.pop();
    }
}

}  // namespace context
}  // namespace aisf_trace