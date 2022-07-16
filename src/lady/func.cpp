#include "func.h"

#include "lady_obj.h"

namespace Lady {
LadyFuncObject::LadyFuncObject(Parser::Node *node) : ast_node(node) {}
LadyFuncObject::~LadyFuncObject() {}
void LadyFuncObject::set_ast_node(Parser::Node *node) { ast_node = node; }
LadyObject *LadyFuncObject::run_func(LadyObject *args) {
  // ASTを解析して実行する
  LadyObject *ret = new LadyObject(LADY_NONE);
  return ret;
}
}  // namespace Lady
