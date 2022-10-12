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
#include "tracer.h"

using Lady::LadyObject;
using Lady::LadyValue;
using Parser::Node;

namespace Executor {
class Executor {
 private:
  std::vector<Lady::ScopeObj> scope_obj_stack;
  Tracer tracer;

  LadyObject* translation_unit(const Node* node);
  LadyObject* scope_unit(const Node* node, bool is_create_scope = true,
                         bool is_delete_scope = true);
  LadyObject* statement(const Node* node);
  LadyObject* expression_statement(const Node* node);
  LadyObject* selection_statement(const Node* node);
  LadyObject* iteration_statement(const Node* node);
  LadyObject* jump_statement(const Node* node);
  LadyObject* node_runner(const Node* node);
  LadyObject* external_declaration(const Node* node);
  LadyObject* assignment_expression(const Node* node);
  LadyObject* section_expression(const Node* node);
  LadyObject* conditional_expression(const Node* node);
  LadyObject* logical_or_expression(const Node* node);
  LadyObject* logical_and_expression(const Node* node);
  LadyObject* equality_expression(const Node* node);
  LadyObject* relational_expression(const Node* node);
  LadyObject* additive_expression(const Node* node);
  LadyObject* multiplicative_expression(const Node* node);
  LadyObject* postfix_expression(const Node* node);
  LadyObject* call_expression(const Node* node);
  LadyObject* primary_expression(const Node* node);
  LadyObject* parameter_list(const Node* node);
  LadyObject* parameter(const Node* node);
  LadyObject* constant(const Node* node);
  LadyObject* comment(const Node* node);
  LadyObject* number_constant(const Node* node);
  LadyObject* string_constant(const Node* node);
  LadyObject* function_definition(const Node* node);
  LadyObject* parameter_type_list(const Node* node);
  LadyObject* parameter_type(const Node* node);
  LadyObject* variable_declaration(const Node* node);
  const LadyObject* identifier(const Node* node);
  const LadyObject* get_obj_from_scope_stack(std::string identifier);
  void set_obj_in_scope_stack(std::string identifier, LadyObject* obj);

 public:
  Executor();
  ~Executor();
  LadyObject* run_ast(Node* ast_node);
};
};  // namespace Executor

#endif  // SRC_EXECUTOR_EXECUTOR_H_
