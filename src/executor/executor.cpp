#include "executor.h"

using enum Parser::NodeType;
using enum Tokenizer::TokenType;

namespace Executor {
void Executor::run_ast(Parser::Node* ast_node) {
  LadyValue* value = node_runner(ast_node);
  printf("%d\n", value->get_num());
  delete value;
}
LadyValue* Executor::node_runner(Parser::Node* node) {
  Parser::NodeType type = node->type;
  if (type == CONSTANT_EXPRESSION || type == ADDITIVE_EXPRESSION ||
      type == MULTIPLICATIVE_EXPRESSION) {
    if (node->is_lr) {
      return run_expr(node);
    }
  }
  if (type == PRIMARY_EXPRESSION) {
    if (node->token.type == Tokenizer::ANY_TOKEN) {
      LadyValue* value = new LadyValue(Lady::LADY_NUM);
      value->set_num(std::stod(node->token.op));
      return value;
    } else {
      return node_runner(node->children[0]);
    }
  }
  if (type == TRANSLATION_UNIT) {
    // TODO(s): 子が居ない場合、子が複数いる場合
    return node_runner(node->children[0]);
  }
  return new LadyValue();
}
LadyValue* Executor::run_expr(Parser::Node* node) {
  LadyValue* ret = new LadyValue(Lady::LADY_NUM);
  LadyValue* l_value = node_runner(node->children[0]);
  LadyValue* r_value = node_runner(node->children[1]);
  switch (node->token.type) {
    case ADD_OP_TOKEN:
      ret->set_num(l_value->get_num() + r_value->get_num());
      break;
    case SUB_OP_TOKEN:
      ret->set_num(l_value->get_num() - r_value->get_num());
      break;
    case MUL_OP_TOKEN:
      ret->set_num(l_value->get_num() * r_value->get_num());
      break;
    case DIV_OP_TOKEN:
      ret->set_num(l_value->get_num() / r_value->get_num());
      break;
    default:
      ret->set_num(-1);
      break;
  }
  delete l_value;
  delete r_value;
  return ret;
}
}  // namespace Executor
