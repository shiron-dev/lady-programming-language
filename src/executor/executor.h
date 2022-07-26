#ifndef SRC_EXECUTOR_EXECUTOR_H_
#define SRC_EXECUTOR_EXECUTOR_H_

#include <iostream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

#include "../lady/lady_obj.h"
#include "../lady/scope_obj.h"
#include "../parser/parser_obj.h"

using Lady::LadyObject;
using Lady::LadyValue;

namespace Executor {
bool is_value_in_scope(const Lady::ScopeObj& scope, std::string var_name);

class Executor {
 private:
  std::stack<bool> is_jump_stack;
  std::vector<Lady::ScopeObj> scope_obj_stack;
  LadyObject* node_runner(Parser::Node* node);
  LadyObject* run_scope(Parser::Node* node, bool is_scope_create = true,
                        bool is_scope_delete = true);
  LadyObject* run_expr(Parser::Node* node);
  LadyObject* run_logical_expr(Parser::Node* node);
  LadyObject* run_section_expr(Parser::Node* node);
  LadyObject* run_func(Parser::Node* node);
  LadyObject* primary_node_to_obj(Parser::Node* node);
  LadyObject* declaration(Parser::Node* node);
  LadyObject* assign_var(Parser::Node* node);
  LadyObject* get_var(Parser::Node* node);
  LadyObject* get_variable(std::string var_name);
  LadyObject* func_def(Parser::Node* node);
  void set_variable(std::string var_name, LadyObject* obj);
  void delete_top_scope_obj();

 public:
  Executor();
  ~Executor();
  void run_ast(Parser::Node* ast_node);
};
};  // namespace Executor

#endif  // SRC_EXECUTOR_EXECUTOR_H_
