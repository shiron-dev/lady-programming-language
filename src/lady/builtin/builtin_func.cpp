#include "builtin_func.h"

#include "../lady_obj.h"

namespace Lady {
namespace BuiltIn {
LadyBuiltInFuncPrint::LadyBuiltInFuncPrint() {}
LadyBuiltInFuncPrint::~LadyBuiltInFuncPrint() {}
std::vector<LadyObject *> LadyBuiltInFuncPrint::run_func(
    std::map<std::string, LadyObject *> args) {
  std::string str = "";
  for (std::pair<std::string, LadyObject *> obj : args) {
    if (obj.second->get_value()->get_type() == Lady::LADY_NUM) {
      str += std::to_string(obj.second->get_value()->get_num()) + " ";
    }
  }
  printf("%s\n", str.c_str());
  std::vector<LadyObject *> ret;
  return ret;
}
LadyFuncObject *get_lady_builtin_func(BuiltInFuncType func_type) {
  switch (func_type) {
    case PRINT:
      return new LadyBuiltInFuncPrint();
  }
  return new LadyFuncObject();
}
}  // namespace BuiltIn
}  // namespace Lady
