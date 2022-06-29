#include "parser_obj.h"

Node::Node(node_type type, std::string token) : type(type), token(token) {}

Node::~Node() {
  while (!children.empty()) {
    const Node* node = children.back();
    children.pop_back();
    delete node;
  }
}

std::string node_type_to_str(node_type type) {
  switch (type) {
    case TRANSLATION_UNIT:
      return "translation-unit";
    case CONSTANT_EXPRESSION:
      return "constant-expression";
    case LOGICAL_OR_EXPRESSION:
      return "logical-or-expression";
    case LOGICAL_AND_EXPRESSION:
      return "logical-and-expression";
    case EQUALITY_EXPRESSION:
      return "equality-expression";
    case RELATIONAL_EXPRESSION:
      return "relational-expression";
    case ADDITIVE_EXPRESSION:
      return "additive-expression";
    case MULTIPLICATIVE_EXPRESSION:
      return "multiplicative-expression";
    case CAST_EXPRESSION:
      return "cast-expression";
    case UNARY_EXPRESSION:
      return "unary-expression";
    case POSTFIX_EXPRESSION:
      return "postfix-expression";
    case PRIMARY_EXPRESSION:
      return "primary-expression";
    case NUMBER_LITERAL:
      return "number-literal";
    case CONSTANT:
      return "constant";
    default:
      return "unknown";
  }
}
