#include "func.h"

namespace Lady {
LadyFuncObject::LadyFuncObject(Parser::Node *node) : ast_node(node) {}
LadyFuncObject::~LadyFuncObject() {}
void LadyFuncObject::set_ast_node(Parser::Node *node) { ast_node = node; }
std::vector<LadyObject *> LadyFuncObject::run_func(
    std::map<std::string, LadyObject *> args) {
  // ASTを解析して実行する
  std::vector<LadyObject *> ret;
  return ret;
}
}  // namespace Lady
