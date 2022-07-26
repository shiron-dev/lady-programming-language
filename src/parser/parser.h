#ifndef SRC_PARSER_PARSER_H_
#define SRC_PARSER_PARSER_H_

#include <stack>
#include <string>
#include <vector>

#include "../tokenizer/tokenizer.h"
#include "parser_obj.h"

namespace Parser {

void print_node(Node* parent_node, int deep = 0);

class Parser {
 private:
  Tokenizer::Tokenizer tokenizer;
  Node* create_node_by_lr(NodeType type, Node* left, Node* right);
  Node* statement();
  Node* translation_unit();
  Node* scope_unit();
  Node* constant_expr();
  Node* equality_expression();
  Node* relational_expression();
  Node* add_expr();
  Node* mul_expr();
  Node* postfix_expr();
  Node* primary_expr();
  Node* assignment_expression();
  Node* direct_declarator();
  Node* param_type_list();
  Node* param_declaration();
  Node* function_definition();
  Node* declaration();
  Node* init_declarator();
  Node* section_expression();
  Node* selection_statement();
  Node* iteration_statement();
  Node* jump_statement();

 public:
  explicit Parser(Tokenizer::Tokenizer tokenizer);
  Node* get_parse_node();
};
}  // namespace Parser

#endif  // SRC_PARSER_PARSER_H_
