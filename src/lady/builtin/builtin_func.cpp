#include "builtin_func.h"

#include "../lady_obj.h"

namespace Lady {
namespace BuiltIn {
LadyBuiltInFuncPrint::LadyBuiltInFuncPrint() {}
LadyBuiltInFuncPrint::~LadyBuiltInFuncPrint() {}
std::vector<LadyObject *> LadyBuiltInFuncPrint::run_func(LadyObject *args) {
  std::string str = "";
  for (LadyObject *obj : args->children) {
    if (obj->get_value()->get_type() == Lady::LADY_NUM) {
      str += std::to_string(obj->get_value()->get_num()) + " ";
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
    default:
      break;
  }
  return new LadyFuncObject();
}
BuiltInFuncType get_builtin_func_type_by_name(std::string name) {
  if (name == "print") return PRINT;

  return NONE;
}
}  // namespace BuiltIn
}  // namespace Lady
