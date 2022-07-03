#include "parser.h"

#include <iostream>

namespace Parser {
void print_node(Parser::Node* parent_node, int deep) {
  std::string nest_str = "";
  for (int i = 0; i < deep; i++) {
    nest_str += "|";
  }
  if (parent_node->children.size() == 0) {
    printf("%s\t:%s:\t:%s:\n", nest_str.c_str(), parent_node->token.op.c_str(),
           Parser::node_type_to_str(parent_node->type).c_str());
  } else {
    printf("%s:%s:\t:%s:\n", nest_str.c_str(), parent_node->token.op.c_str(),
           Parser::node_type_to_str(parent_node->type).c_str());
    for (Parser::Node* c_node : parent_node->children) {
      print_node(c_node, deep + 1);
    }
  }
}

Node* Parser::get_parse_node() {
  Node* root_node = new Node();

  return root_node;
}
}  // namespace Parser
