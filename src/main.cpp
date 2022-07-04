#include <iostream>
#include <stack>

#include "executor/executor.h"
#include "parser/parser.h"

int main() {
  Parser::Parser parser =
      Parser::Parser(Tokenizer::Tokenizer("1+15+3*(3+4)-20/2"));
  Parser::Node *root_node = parser.get_parse_node();
  print_node(root_node);
  Executor::Executor executor;
  executor.run_ast(root_node);
  delete root_node;

  return 0;
}
