#include <iostream>
#include <stack>

#include "executor/executor.h"
#include "parser/parser.h"

int main() {
  Parser::Parser parser =
      Parser::Parser(Tokenizer::Tokenizer("print(\"Hello\", 22-10, 5/3)"));
  Parser::Node *root_node = parser.get_parse_node();
  print_node(root_node);
  Executor::Executor executor;
  executor.run_ast(root_node);
  delete root_node;

  return 0;
}
