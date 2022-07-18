#include "parser.h"

#include <cstring>
#include <iostream>

#define BOOL_TRUE_LITERAL_OP "true"
#define BOOL_FALSE_LITERAL_OP "false"

namespace Parser {
void print_node(Node* parent_node, int deep) {
  std::string nest_str = "";
  for (int i = 0; i < deep; i++) {
    nest_str += "|";
  }
  if (parent_node->children.size() == 0) {
    printf("%s\t:%s:\t:%s:\t\t%s:%d,%d(%d)\n", nest_str.c_str(),
           parent_node->token.op.c_str(),
           get_str_from_node_type(parent_node->type).c_str(),
           parent_node->token.code_place.file_name.c_str(),
           parent_node->token.code_place.line_no,
           parent_node->token.code_place.line_str_no,
           parent_node->token.indent_no);
  } else {
    printf("%s:%s:\t:%s:\t\t%s:%d,%d(%d)\n", nest_str.c_str(),
           parent_node->token.op.c_str(),
           get_str_from_node_type(parent_node->type).c_str(),
           parent_node->token.code_place.file_name.c_str(),
           parent_node->token.code_place.line_no,
           parent_node->token.code_place.line_str_no,
           parent_node->token.indent_no);
    for (Node* c_node : parent_node->children) {
      print_node(c_node, deep + 1);
    }
  }
}

Parser::Parser(Tokenizer::Tokenizer tokenizer) : tokenizer(tokenizer) {}

Node* Parser::get_parse_node() { return translationUnit(); }

Node* Parser::create_node_by_lr(NodeType type, Node* left, Node* right) {
  Node* node = new Node(type);
  if (left == nullptr || right == nullptr) {
    return nullptr;
  }
  node->is_lr = true;
  node->children.push_back(left);
  node->children.push_back(right);

  return node;
}

Node* Parser::translationUnit() {
  Node* node = new Node();
  node->type = TRANSLATION_UNIT;
  while (true) {
    node->children.push_back(node_parse());
    if (!tokenizer.consume(Tokenizer::NEW_LINE_TOKEN)) {
      break;
    }
  }
  return node;
}
Node* Parser::node_parse() { return directDeclarator(); }

Node* Parser::expr() {
  Node* node = mul();
  while (true) {
    if (node == nullptr) {
      return node;
    }
    if (tokenizer.consume(Tokenizer::ADD_OP_TOKEN) ||
        tokenizer.consume(Tokenizer::SUB_OP_TOKEN)) {
      Tokenizer::TokenObj token = tokenizer.get_last_token();
      node = create_node_by_lr(CONSTANT_EXPRESSION, node, mul());
      node->token = token;
    } else {
      return node;
    }
  }
}
Node* Parser::mul() {
  Node* node = primary();
  while (true) {
    if (node == nullptr) {
      return node;
    }
    if (tokenizer.consume(Tokenizer::MUL_OP_TOKEN) ||
        tokenizer.consume(Tokenizer::DIV_OP_TOKEN)) {
      Tokenizer::TokenObj token = tokenizer.get_last_token();
      node = create_node_by_lr(MULTIPLICATIVE_EXPRESSION, node, primary());
      node->token = token;
    } else {
      return node;
    }
  }
}
Node* Parser::primary() {
  if (tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
    Node* node = new Node();
    node->type = PRIMARY_EXPRESSION;
    node->token = tokenizer.get_last_token();
    node->children.push_back(expr());
    if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
      std::cout << "NO BRACKETS ERROR" << std::endl;
    }
    std::cout << "DEBUG:::PRIMARY" << std::endl;
    return node;
  }
  if (tokenizer.consume(Tokenizer::DOUBLE_QUOTE_OP_TOKEN)) {
    Node* node = new Node();
    node->type = PRIMARY_EXPRESSION;
    Node* str_node = new Node();
    node->children.push_back(str_node);
    str_node->type = STRING_LITERAL;
    str_node->token = tokenizer.get_last_token();
    str_node->token.op = "";
    while (tokenizer.while_token_before(Tokenizer::DOUBLE_QUOTE_OP_TOKEN)) {
      str_node->token.op += tokenizer.get_last_token().op;
    }
    tokenizer.consume(Tokenizer::DOUBLE_QUOTE_OP_TOKEN);
    return node;
  }
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    Node* node = new Node();
    node->type = PRIMARY_EXPRESSION;
    node->children.push_back(new Node());
    Tokenizer::TokenObj token = tokenizer.get_last_token();
    if (token.op == BOOL_TRUE_LITERAL_OP || token.op == BOOL_FALSE_LITERAL_OP) {
      node->children[0]->type = BOOL_LITERAL;
    } else {
      node->children[0]->type = NUMBER_LITERAL;
    }
    node->children[0]->token = token;
    return node;
  }
  std::cout << "NO ANY TOKEN" << std::endl;
  return nullptr;
}
Node* Parser::directDeclarator() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    if (tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
      Node* node = new Node();
      node->token = tokenizer.get_token_at_by_current(-2);
      node->type = DIRECT_DECLARATOR;
      Node* param_node = paramTypeList();
      // param_node->token = tokenizer.get_last_token();
      node->children.push_back(param_node);
      if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
        std::cout << "NO BRACKETS ERROR AT DIRECT DECLARATOR" << std::endl;
      }
      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return expr();
}
Node* Parser::paramTypeList() {
  Node* node = new Node();
  node->type = PARAMETER_TYPE_LIST;
  while (true) {
    Node* param = paramDeclaration();
    node->children.push_back(param);
    if (!tokenizer.consume(Tokenizer::COMMA_OP_TOKEN)) {
      return node;
    }
  }
}
Node* Parser::paramDeclaration() {
  Node* node = new Node();
  node->type = PARAMETER_DECLARATION;
  node->children.push_back(node_parse());
  return node;
}

}  // namespace Parser
