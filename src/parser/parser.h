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
  Node* node_parse();
  Node* translationUnit();
  Node* expr();
  Node* mul();
  Node* primary();
  Node* directDeclarator();
  Node* paramTypeList();
  Node* paramDeclaration();

 public:
  explicit Parser(Tokenizer::Tokenizer tokenizer);
  Node* get_parse_node();
};
}  // namespace Parser

#endif  // SRC_PARSER_PARSER_H_
