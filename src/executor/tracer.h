#ifndef SRC_EXECUTOR_TRACER_H_
#define SRC_EXECUTOR_TRACER_H_

#include <iostream>
#include <stack>

#include "../common/utility.h"

namespace Executor {
struct ScopeTracer {
  std::string scope_name;
  utility::CodePlace code_place;
  ScopeTracer(std::string scope_name, utility::CodePlace code_place)
      : scope_name(scope_name), code_place(code_place) {}
};

class Tracer {
 private:
  std::stack<ScopeTracer> scope_tracer_stack;

 public:
  void in_scope(ScopeTracer scope);
  void out_scope();
  std::stack<ScopeTracer> get_trace() const;
};
}  // namespace Executor

#endif  // SRC_EXECUTOR_TRACER_H_
