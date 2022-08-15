#include <iostream>
#include <map>
#include <stack>
#include <utility>

#include "command.h"
#include "common/utility.h"
// #include "executor/executor.h"
#include "file_io.h"
#include "parser/parser.h"

int main(int argc, char* argv[]) {
  auto options = Command::get_command_option_map(argc, argv);

  std::string file_data = "";
  std::string file_name = "";
  if (utility::has_in_map(options, Command::FILE_NAME)) {
    file_name = options[Command::FILE_NAME];
    file_data = file_io::get_file_data(file_name);
  }

  if (file_data == "") {
    std::cout << "No input file." << std::endl;
    return 0;
  }
  Parser::Parser parser =
      Parser::Parser(Tokenizer::Tokenizer(file_data, file_name));
  Parser::Node* root_node = parser.get_parse_node();
  if (utility::has_in_map(options, Command::DISPLAY_AST)) {
    Parser::print_node(root_node);
  }
  /*
  Executor::Executor executor;
  if (!utility::has_in_map(options, Command::NOT_EXECUTOR)) {
    executor.run_ast(root_node);
  }
  */
  delete root_node;

  return 0;
}
