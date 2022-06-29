#ifndef SRC_PARSER_PARSER_OBJ_H_
#define SRC_PARSER_PARSER_OBJ_H_

#include <string>
#include <vector>

enum node_type {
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

class Node {
 public:
  std::vector<Node*> children;
  node_type type;
  std::string token;
  Node(node_type type = TRANSLATION_UNIT, std::string token = "");
  ~Node();
};

std::string node_type_to_str(node_type type);

#endif  // SRC_PARSER_PARSER_OBJ_H_
