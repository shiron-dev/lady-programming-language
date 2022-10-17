#ifndef SRC_ERROR_H_
#define SRC_ERROR_H_

#include <string>

#include "common/utility.h"
#include "executor/tracer.h"

class Error {
 public:
  std::string msg = "";
  utility::CodePlace code_place;
  bool is_trace = false;
  Executor::Tracer tracer;

  Error(std::string msg, utility::CodePlace code_place);
  Error(std::string msg, utility::CodePlace code_place,
        Executor::Tracer tracer);
  Error(std::string msg, Executor::Tracer tracer);
};

void throw_error(const Error& error);

#endif  // SRC_ERROR_H_
