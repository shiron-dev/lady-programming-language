#ifndef SRC_LADY_FUNC_H_
#define SRC_LADY_FUNC_H_

#include <map>
#include <string>
#include <vector>

#include "../parser/parser.h"

namespace Lady {
// プロトタイプ宣言
class LadyObject;

class LadyFuncObject {
 private:
  Parser::Node *ast_node;
  // 実行中に生成されたローカル変数の溜まり場
  std::map<std::string, LadyObject *> private_value_list;
  bool is_builtin = false;

 public:
  explicit LadyFuncObject(Parser::Node *node = nullptr);
  void set_ast_node(Parser::Node *node);
  std::vector<LadyObject *> run_func(std::map<std::string, LadyObject *> args);
};
}  // namespace Lady

#endif  // SRC_LADY_FUNC_H_
