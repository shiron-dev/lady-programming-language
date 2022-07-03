#include "parser.h"

#include <iostream>

namespace Parser {
Parser::Parser(std::string code_str)
    : tokenizer(Tokenizer::Tokenizer(code_str)) {}

Node* Parser::get_parse_node() {
  Node* root_node = new Node();

  return root_node;
}
}  // namespace Parser
