#include "parser_obj.h"

namespace Parser {
Node::Node(NodeType type) : type(type) {}
Node::Node(const Node& node) {
  for (const Node* c_node : node.children) {
    this->children.push_back(new Node(*c_node));
  }
  this->type = node.type;
  this->token = node.token;
  this->is_lr = node.is_lr;
}

Node::~Node() {
  while (!children.empty()) {
    const Node* node = children.back();
    children.pop_back();
    delete node;
  }
}

std::string get_str_from_node_type(NodeType type) {
  switch (type) {
    case TRANSLATION_UNIT:
      return "translation-unit";
    case DIRECT_DECLARATOR:
      return "direct-declarator";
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
    case STRING_LITERAL:
      return "string-literal";
    case BOOL_LITERAL:
      return "bool-literal";
    case CONSTANT:
      return "constant";
    case PARAMETER_TYPE_LIST:
      return "parameter-type-list";
    case PARAMETER_DECLARATION:
      return "parameter-declaration";
    case DECLARATION:
      return "declaration";
    case FUNCTION_DEFINITION:
      return "function-definition";
    case VARIABLE_IDENTIFIER:
      return "variable-identifier";
    case ASSIGNMENT_EXPRESSION:
      return "assignment-expression";
    case COMMENT:
      return "comment";
    case SECTION_EXPRESSION:
      return "section-expression";
    case SCOPE_UNIT:
      return "scope-unit";
    case EXPRESSION_STATEMENT:
      return "expression-statement";
    case SELECTION_STATEMENT:
      return "selection-statement";
    case ITERATION_STATEMENT:
      return "iteration-statement";
    case JUMP_STATEMENT:
      return "jump_statement";
    default:
      return "unknown";
  }
}
}  // namespace Parser
