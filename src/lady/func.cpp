#include "func.h"

namespace Lady {
LadyFuncObject::LadyFuncObject(Parser::Node *node) : ast_node(node) {}
void LadyFuncObject::set_ast_node(Parser::Node *node) { ast_node = node; }
std::vector<LadyObject *> run_func(std::map<std::string, LadyObject> args) {
  std::vector<LadyObject *> ret;
  return ret;
}
}  // namespace Lady
