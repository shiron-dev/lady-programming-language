#include "tracer.h"

namespace Executor {
void Tracer::in_scope(ScopeTracer scope) { scope_tracer_stack.push(scope); }

void Tracer::out_scope() { scope_tracer_stack.pop(); }

std::stack<ScopeTracer> Tracer::get_trace() const { return scope_tracer_stack; }
}  // namespace Executor
