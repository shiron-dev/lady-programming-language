#include "builtin_func.h"

#include "../lady_obj.h"

namespace Lady {
namespace BuiltIn {
LadyBuiltInFuncPrint::LadyBuiltInFuncPrint() {}
LadyBuiltInFuncPrint::~LadyBuiltInFuncPrint() {}
LadyObject *LadyBuiltInFuncPrint::run_func(LadyObject *args) {
  std::string str = "";
  for (LadyObject *obj : args->get_value()->children) {
    str += obj->get_value()->get_to_str() + " ";
  }
  printf("%s\n", str.c_str());
  LadyObject *ret = new LadyObject(LADY_NONE);
  return ret;
}
LadyBuiltInFuncInput::LadyBuiltInFuncInput() {}
LadyBuiltInFuncInput::~LadyBuiltInFuncInput() {}
LadyObject *LadyBuiltInFuncInput::run_func(LadyObject *args) {
  std::string str;
  std::getline(std::cin, str);
  char *endptr;
  double d = strtol(str.c_str(), &endptr, 10);
  LadyObject *obj = new LadyObject(Lady::LADY_VALUE);
  if (str.c_str() != endptr) {
    obj->get_value()->set_type(Lady::LADY_NUM);
    obj->get_value()->set_num(d);
  } else {
    obj->get_value()->set_type(Lady::LADY_STRING);
    obj->get_value()->set_str(str);
  }
  return obj;
}

LadyFuncObject *get_lady_builtin_func(BuiltInFuncType func_type) {
  switch (func_type) {
    case PRINT:
      return new LadyBuiltInFuncPrint();
    case INPUT:
      return new LadyBuiltInFuncInput();
    default:
      break;
  }
  return new LadyFuncObject();
}
BuiltInFuncType get_builtin_func_type_by_name(std::string name) {
  if (name == "print") return PRINT;
  if (name == "input") return INPUT;

  return NONE;
}
}  // namespace BuiltIn
}  // namespace Lady
