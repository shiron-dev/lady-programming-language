#ifndef SRC_LADY_FUNC_H_
#define SRC_LADY_FUNC_H_

#include <map>
#include <string>
#include <vector>

#include "../parser/parser.h"

#define LADY_RET_ERROR nullptr

namespace Lady {
// プロトタイプ宣言
class LadyObject;

class LadyFuncObject {
 private:
  Parser::Node *ast_node;

 public:
  explicit LadyFuncObject(Parser::Node *node = nullptr);
  explicit LadyFuncObject(const LadyFuncObject &func);
  virtual ~LadyFuncObject();
  void set_ast_node(Parser::Node *node);
  Parser::Node *get_ast_node() const;
  virtual LadyObject *run_func(LadyObject *args) const;
  // 引数の表
  std::vector<std::string> arg_list;
  bool is_builtin = false;
};
}  // namespace Lady

#endif  // SRC_LADY_FUNC_H_
