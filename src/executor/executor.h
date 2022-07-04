#ifndef SRC_EXECUTOR_EXECUTOR_H_
#define SRC_EXECUTOR_EXECUTOR_H_

#include <iostream>

#include "../lady/lady_obj.h"
#include "../parser/parser_obj.h"

using Lady::LadyValue;

namespace Executor {
class Executor {
 private:
  LadyValue* node_runner(Parser::Node* node);
  LadyValue* run_expr(Parser::Node* node);

 public:
  void run_ast(Parser::Node* ast_node);
};
};  // namespace Executor

#endif  // SRC_EXECUTOR_EXECUTOR_H_
