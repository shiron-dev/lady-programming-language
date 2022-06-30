#ifndef SRC_PARSER_PARSER_OBJ_H_
#define SRC_PARSER_PARSER_OBJ_H_

#include <string>
#include <vector>

namespace Parser {
enum NodeType {
  TRANSLATION_UNIT,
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
  NUMBER_LITERAL,
  CONSTANT,
};
enum TokenType { ADD_OP_TOKEN, SUB_OP_TOKEN, MUL_OP_TOKEN, DIV_OP_TOKEN };

class Node {
 public:
  std::vector<Node*> children;
  NodeType type;
  std::string token;
  bool is_lr = false;  // 左辺右辺を持つかどうか
  explicit Node(NodeType type = TRANSLATION_UNIT, std::string token = "");
  ~Node();
};

std::string node_type_to_str(NodeType type);
}  // namespace Parser

#endif  // SRC_PARSER_PARSER_OBJ_H_
