#include "executor.h"

namespace Executor {
void Executor::run_ast(Parser::Node* ast_node) {
  LadyValue value = node_runner(ast_node);
  printf("%f\n", value.get_num());
}
LadyValue Executor::node_runner(Parser::Node* node) {
  Parser::NodeType type = node->type;
  if (type == Parser::CONSTANT_EXPRESSION ||
      type == Parser::ADDITIVE_EXPRESSION ||
      type == Parser::MULTIPLICATIVE_EXPRESSION) {
    if (node->is_lr) {
      return run_expr(node);
    }
  }
  if (type == Parser::PRIMARY_EXPRESSION) {
    if (node->token.type == Tokenizer::ANY_TOKEN) {
      LadyValue value(Lady::LADY_NUM);
      value.set_num(std::stod(node->token.op));
      return value;
    } else {
      return node_runner(node->children[0]);
    }
  }
  if (type == Parser::TRANSLATION_UNIT) {
    // TODO(s): 子が居ない場合、子が複数いる場合
    return node_runner(node->children[0]);
  }
  return LadyValue();
}
LadyValue Executor::run_expr(Parser::Node* node) {
  LadyValue ret = LadyValue(Lady::LADY_NUM);
  LadyValue l_value = node_runner(node->children[0]);
  LadyValue r_value = node_runner(node->children[1]);
  switch (node->token.type) {
    case Tokenizer::ADD_OP_TOKEN:
      ret.set_num(l_value.get_num() + r_value.get_num());
      break;
    case Tokenizer::SUB_OP_TOKEN:
      ret.set_num(l_value.get_num() - r_value.get_num());
      break;
    case Tokenizer::MUL_OP_TOKEN:
      ret.set_num(l_value.get_num() * r_value.get_num());
      break;
    case Tokenizer::DIV_OP_TOKEN:
      ret.set_num(l_value.get_num() / r_value.get_num());
      break;
    default:
      ret.set_num(-1);
      break;
  }
  return ret;
}
}  // namespace Executor
