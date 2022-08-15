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
    case SCOPE_UNIT:
      return "scope-unit";
    case STATEMENT:
      return "statement";
    case EXPRESSION_STATEMENT:
      return "expression-statement";
    case SELECTION_STATEMENT:
      return "selection-statement";
    case ITERATION_STATEMENT:
      return "iteration-statement";
    case JUMP_STATEMENT:
      return "jump-statement";
    case EXPRESSION:
      return "expression";
    case EXTERNAL_DECLARATION:
      return "external-declaration";
    case ASSIGNMENT_EXPRESSION:
      return "assignment-expression";
    case SECTION_EXPRESSION:
      return "section-expression";
    case CONDITIONAL_EXPRESSION:
      return "conditional-expression";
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
    case POSTFIX_EXPRESSION:
      return "postfix-expression";
    case CALL_EXPRESSION:
      return "call-expression";
    case PRIMARY_EXPRESSION:
      return "primary-expression";
    case PARAMETER_LIST:
      return "parameter-list";
    case PARAMETER:
      return "parameter";
    case IDENTIFIER:
      return "identifier";
    case CONSTANT:
      return "constant";
    case COMMENT:
      return "comment";
    case NUMBER_CONSTANT:
      return "number-constant";
    case STRING_CONSTANT:
      return "string-constant";
    case FUNCTION_DEFINITION:
      return "function-definition";
    case PARAMETER_TYPE_LIST:
      return "parameter-type-list";
    case PARAMETER_TYPE:
      return "parameter-type";
    case VARIABLE_DECLARATION:
      return "variable-declaration";
    default:
      return "unknown";
  }
}
}  // namespace Parser
