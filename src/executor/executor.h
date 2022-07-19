#ifndef SRC_EXECUTOR_EXECUTOR_H_
#define SRC_EXECUTOR_EXECUTOR_H_

#include <iostream>
#include <stack>

#include "../lady/lady_obj.h"
#include "../lady/namespace.h"
#include "../parser/parser_obj.h"

using Lady::LadyObject;
using Lady::LadyValue;

namespace Executor {

class Executor {
 private:
  std::stack<Lady::NameSpaceObj> namespaceStack;
  LadyObject* node_runner(Parser::Node* node);
  LadyObject* run_expr(Parser::Node* node);
  LadyObject* run_logical_expr(Parser::Node* node);
  LadyObject* run_func(Parser::Node* node);
  LadyObject* primary_node_to_obj(Parser::Node* node);
  LadyObject* declaration(Parser::Node* node);
  LadyObject* assign_var(Parser::Node* node);
  LadyObject* get_var(Parser::Node* node);

 public:
  Executor();
  ~Executor();
  void run_ast(Parser::Node* ast_node);
};
};  // namespace Executor

#endif  // SRC_EXECUTOR_EXECUTOR_H_
