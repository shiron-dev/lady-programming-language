#include <iostream>
#include <stack>

#include "parser/parser.h"

int main() {
  Parser::Parser parser =
      Parser::Parser(Tokenizer::Tokenizer("10+10+20*(30+40)"));
  Parser::Node *root_node = parser.get_parse_node();
  print_node(root_node);
  delete root_node;

  return 0;
}
