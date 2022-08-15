#ifndef SRC_PARSER_PARSER_OBJ_H_
#define SRC_PARSER_PARSER_OBJ_H_

#include <string>
#include <vector>

#include "../tokenizer/tokenizer.h"

namespace Parser {
enum NodeType {
  TRANSLATION_UNIT,
  SCOPE_UNIT,
  STATEMENT,
  EXPRESSION_STATEMENT,
  SELECTION_STATEMENT,
  ITERATION_STATEMENT,
  JUMP_STATEMENT,
  EXPRESSION,
  EXTERNAL_DECLARATION,
  ASSIGNMENT_EXPRESSION,
  SECTION_EXPRESSION,
  CONDITIONAL_EXPRESSION,
  LOGICAL_OR_EXPRESSION,
  LOGICAL_AND_EXPRESSION,
  EQUALITY_EXPRESSION,
  RELATIONAL_EXPRESSION,
  ADDITIVE_EXPRESSION,
  MULTIPLICATIVE_EXPRESSION,
  POSTFIX_EXPRESSION,
  CALL_EXPRESSION,
  PRIMARY_EXPRESSION,
  PARAMETER_LIST,
  PARAMETER,
  IDENTIFIER,
  CONSTANT,
  COMMENT,
  NUMBER_CONSTANT,
  STRING_CONSTANT,
  FUNCTION_DEFINITION,
  PARAMETER_TYPE_LIST,
  PARAMETER_TYPE,
  VARIABLE_DECLARATION,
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
