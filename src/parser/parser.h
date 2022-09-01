#ifndef SRC_PARSER_PARSER_H_
#define SRC_PARSER_PARSER_H_

#include <stack>
#include <string>
#include <vector>

#include "../tokenizer/tokenizer.h"
#include "parser_obj.h"

namespace Parser {

void print_node(const Node* parent_node, int deep = 0);

class Parser {
 private:
  Tokenizer::Tokenizer tokenizer;
  Node* create_node_by_lr(NodeType type, Node* left, Node* right);
  Node* translation_unit();
  Node* scope_unit();
  Node* statement();
  Node* expression_statement();
  Node* selection_statement();
  Node* iteration_statement();
  Node* jump_statement();
  Node* expression();
  Node* external_declaration();
  Node* assignment_expression();
  Node* section_expression();
  Node* conditional_expression();
  Node* logical_or_expression();
  Node* logical_and_expression();
  Node* equality_expression();
  Node* relational_expression();
  Node* additive_expression();
  Node* multiplicative_expression();
  Node* postfix_expression();
  Node* call_expression();
  Node* primary_expression();
  Node* parameter_list();
  Node* parameter();
  Node* identifier();
  Node* constant();
  Node* comment();
  Node* number_constant();
  Node* string_constant();
  Node* function_definition();
  Node* parameter_type_list();
  Node* parameter_type();
  Node* variable_declaration();

 public:
  explicit Parser(Tokenizer::Tokenizer tokenizer);
  Node* get_parse_node();
};
}  // namespace Parser

#endif  // SRC_PARSER_PARSER_H_
