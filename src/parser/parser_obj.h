#ifndef SRC_PARSER_PARSER_OBJ_H_
#define SRC_PARSER_PARSER_OBJ_H_

#include <string>
#include <vector>

#include "../tokenizer/tokenizer.h"

namespace Parser {
enum NodeType {
  TRANSLATION_UNIT,
  DIRECT_DECLARATOR,
  CONSTANT_EXPRESSION,
  LOGICAL_OR_EXPRESSION,
  LOGICAL_AND_EXPRESSION,
  EQUALITY_EXPRESSION,
  RELATIONAL_EXPRESSION,
  ADDITIVE_EXPRESSION,
  MULTIPLICATIVE_EXPRESSION,
  CAST_EXPRESSION,
  UNARY_EXPRESSION,
  POSTFIX_EXPRESSION,
  PRIMARY_EXPRESSION,
  ASSIGNMENT_EXPRESSION,
  NUMBER_LITERAL,
  STRING_LITERAL,
  BOOL_LITERAL,
  CONSTANT,
  PARAMETER_TYPE_LIST,
  PARAMETER_DECLARATION,
  DECLARATION,
  FUNCTION_DEFINITION,
  VARIABLE_IDENTIFIER,
  COMMENT,
  SECTION_EXPRESSION,
  SCOPE_UNIT,
  EXPRESSION_STATEMENT,
  SELECTION_STATEMENT,
  ITERATION_STATEMENT,
  JUMP_STATEMENT,
};

class Node {
 public:
  explicit Node(const Node& node);
  std::vector<Node*> children;
  NodeType type;
  Tokenizer::TokenObj token;
  bool is_lr = false;  // 左辺右辺を持つかどうか
  explicit Node(NodeType type = TRANSLATION_UNIT);
  ~Node();
};

std::string get_str_from_node_type(NodeType type);
}  // namespace Parser

#endif  // SRC_PARSER_PARSER_OBJ_H_
