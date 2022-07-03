#include <iostream>
#include <stack>

#include "parser/parser.h"

int main() {
  Parser::Parser parser = Parser::Parser("10 + 10\n20*(30+40)");
  Parser::Node *root_node = parser.get_parse_node();
  print_node(root_node);
  delete root_node;

  return 0;
}
