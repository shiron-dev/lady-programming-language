#include <iostream>
#include <stack>

#include "executor/executor.h"
#include "file_io.h"
#include "parser/parser.h"

int main(int argc, char *argv[]) {
  std::string file_data = "print(\"Hello,lady!\")";
  std::string file_name;
  if (2 <= argc) {
    file_data = file_io::get_file_data(argv[1]);
    file_name = argv[1];
  }
  Parser::Parser parser =
      Parser::Parser(Tokenizer::Tokenizer(file_data, file_name));
  Parser::Node *root_node = parser.get_parse_node();
  Parser::print_node(root_node);
  Executor::Executor executor;
  executor.run_ast(root_node);
  delete root_node;

  return 0;
}
