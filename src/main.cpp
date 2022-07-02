#include <iostream>
#include <stack>

#include "parser/parser.h"

void print_node(Parser::Node *start_node);

int main() {
  Parser::Parser parser = Parser::Parser("10 + 10\n20*(30+40)");
  Parser::Node *root_node = parser.get_parse_node();
  print_node(root_node);
  delete root_node;

  return 0;
}

void print_node(Parser::Node *start_node) {
  Parser::Node *c_node = start_node;
  std::stack<Parser::Node *> parent_nodes;
  parent_nodes.push(start_node);
  while (true) {
    if (c_node != parent_nodes.top()) {
      printf("%s\t\t\t::::::%s\n", c_node->token.c_str(),
             Parser::node_type_to_str(c_node->type).c_str());
    }

    if (!c_node->children.empty() && c_node == parent_nodes.top()) {
      // 子を持っている親ノード
      for (size_t i = 0; i < c_node->children.size(); i++) {
        parent_nodes.push(c_node->children[i]);
      }
      c_node = parent_nodes.top();
    } else {
      // 終端ノード
      c_node = parent_nodes.top();
      parent_nodes.pop();
    }
    if (parent_nodes.empty()) {
      break;
    }
  }
}
