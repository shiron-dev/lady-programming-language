#include "error.h"

Error::Error(std::string msg, utility::CodePlace code_place) {
  this->msg = msg;
  this->code_place = code_place;
}
Error::Error(std::string msg, utility::CodePlace code_place,
             Executor::Tracer tracer) {
  this->tracer = tracer;
  this->is_trace = true;
  Error(msg, code_place);
}
Error::Error(std::string msg, Executor::Tracer tracer) {
  this->msg = msg;
  this->tracer = tracer;
  this->is_trace = true;
}

void throw_error(const Error& error) {
  printf("Error(%s:%d:%d): %s\n", error.code_place.file_name.c_str(),
         error.code_place.line_no, error.code_place.line_str_no,
         error.msg.c_str());

  auto trace_stack = error.tracer.get_trace();
  while (!trace_stack.empty()) {
    auto scope_trace = trace_stack.top();
    printf("\t%s(%s:%d:%d)\n", scope_trace.scope_name.c_str(),
           scope_trace.code_place.file_name.c_str(),
           scope_trace.code_place.line_no, scope_trace.code_place.line_str_no);
    trace_stack.pop();
  }

  exit(1);
}
