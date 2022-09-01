#include "func.h"

#include "lady_obj.h"

namespace Lady {
LadyFuncObject::LadyFuncObject(Parser::Node *node) : ast_node(node) {}
LadyFuncObject::LadyFuncObject(const LadyFuncObject &func) {
  this->ast_node = func.ast_node;
  this->arg_list = func.arg_list;
}
LadyFuncObject::~LadyFuncObject() {}
void LadyFuncObject::set_ast_node(Parser::Node *node) { ast_node = node; }
Parser::Node *LadyFuncObject::get_ast_node() const { return ast_node; }
LadyObject *LadyFuncObject::run_func(LadyObject *args) const {
  // ASTを解析して実行する
  LadyObject *ret = new LadyObject(LADY_NONE);
  return ret;
}
}  // namespace Lady
