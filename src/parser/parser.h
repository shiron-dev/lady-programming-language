#ifndef SRC_PARSER_PARSER_H_
#define SRC_PARSER_PARSER_H_

#include <string>
#include <vector>

#include "../tokenizer/tokenizer.h"
#include "parser_obj.h"

namespace Parser {

void print_node(Node* start_node, int deep = 0);

class Parser {
 private:
  Tokenizer::Tokenizer tokenizer;

 public:
  explicit Parser(std::string code_str);
  Node* get_parse_node();
};
}  // namespace Parser

#endif  // SRC_PARSER_PARSER_H_
