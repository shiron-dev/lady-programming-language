#include "parser.h"

#include <iostream>

namespace Parser {
void print_node(Node* parent_node, int deep) {
  std::string nest_str = "";
  for (int i = 0; i < deep; i++) {
    nest_str += "|";
  }
  if (parent_node->children.size() == 0) {
    printf("%s\t:%s:\t:%s:\n", nest_str.c_str(), parent_node->token.op.c_str(),
           get_str_from_node_type(parent_node->type).c_str());
  } else {
    printf("%s:%s:\t:%s:\n", nest_str.c_str(), parent_node->token.op.c_str(),
           get_str_from_node_type(parent_node->type).c_str());
    for (Node* c_node : parent_node->children) {
      print_node(c_node, deep + 1);
    }
  }
}

Parser::Parser(Tokenizer::Tokenizer tokenizer) : tokenizer(tokenizer) {}

Node* Parser::get_parse_node() {
  Node* root_node = new Node();
  root_node->type = TRANSLATION_UNIT;
  root_node->children.push_back(expr());

  return root_node;
}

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
    return node;
  }
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    Node* node = new Node();
    node->type = PRIMARY_EXPRESSION;
    node->token = tokenizer.get_last_token();
    return node;
  }
  std::cout << "NO ANY TOKEN" << std::endl;
  return nullptr;
}

}  // namespace Parser
