#include "builtin_func.h"

#include <cmath>

#include "../lady_obj.h"

namespace Lady {
namespace BuiltIn {
LadyObject *LadyBuiltInFuncPrint::run_func(LadyObject *args) {
  std::string str = "";
  for (auto obj : args->get_value()->children) {
    str += (str == "" ? "" : " ") + obj.second->get_value()->get_to_str();
  }
  printf("%s\n", str.c_str());
  LadyObject *ret = new LadyObject(LADY_NONE);
  return ret;
}
LadyObject *LadyBuiltInFuncInput::run_func(LadyObject *args) {
  std::string str;
  std::getline(std::cin, str);
  char *endptr;
  double d = strtod(str.c_str(), &endptr);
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
LadyObject *LadyBuiltInFuncCastToNum::run_func(LadyObject *args) {
  if (args->get_value()->children.size() != 1) {
    return LADY_RET_ERROR;
  }
  LadyObject *obj = args->get_value()->children[0];
  if (obj->get_value()->get_type() == LADY_NUM) {
    return new LadyObject(*obj);
  }
  LadyObject *ret = new LadyObject(LADY_VALUE);
  ret->get_value()->set_type(LADY_NUM);
  if (obj->get_value()->get_type() == LADY_STRING) {
    char *endptr;
    std::string str = obj->get_value()->get_to_str();
    double d = strtod(str.c_str(), &endptr);
    if (str.c_str() != endptr) {
      ret->get_value()->set_num(d);
      return ret;
    }
  }
  if (obj->get_value()->get_type() == LADY_BOOL) {
    if (obj->get_value()->get_bool()) {
      ret->get_value()->set_num(1);
    } else {
      ret->get_value()->set_num(0);
    }
    return ret;
  }
  delete ret;
  return LADY_RET_ERROR;
}
LadyObject *LadyBuiltInFuncCastToString::run_func(LadyObject *args) {
  if (args->get_value()->children.size() != 1) {
    return LADY_RET_ERROR;
  }
  LadyObject *obj = args->get_value()->children[0].second;
  if (obj->get_value()->get_type() == LADY_STRING) {
    return new LadyObject(*obj);
  }
  LadyObject *ret = new LadyObject(LADY_VALUE);
  ret->get_value()->set_type(LADY_STRING);
  if (obj->get_value()->get_type() == LADY_NUM) {
    if (std::floor(obj->get_value()->get_num()) ==
        obj->get_value()->get_num()) {
      ret->get_value()->set_str(
          std::to_string(static_cast<int64_t>(obj->get_value()->get_num())));
    } else {
      ret->get_value()->set_str(std::to_string(obj->get_value()->get_num()));
    }
    return ret;
  }
  if (obj->get_value()->get_type() == LADY_BOOL) {
    if (obj->get_value()->get_bool()) {
      ret->get_value()->set_str("true");
    } else {
      ret->get_value()->set_str("false");
    }
    return ret;
  }
  delete ret;
  return LADY_RET_ERROR;
}

LadyFuncObject *get_lady_builtin_func(BuiltInFuncType func_type) {
  switch (func_type) {
    case PRINT:
      return new LadyBuiltInFuncPrint();
    case INPUT:
      return new LadyBuiltInFuncInput();
    case CAST_NUM:
      return new LadyBuiltInFuncCastToNum();
    case CAST_STRING:
      return new LadyBuiltInFuncCastToString();
    default:
      break;
  }
  return new LadyFuncObject();
}
BuiltInFuncType get_builtin_func_type_by_name(std::string name) {
  if (name == "print") return PRINT;
  if (name == "input") return INPUT;
  if (name == "num") return CAST_NUM;
  if (name == "string") return CAST_STRING;

  return NONE;
}
}  // namespace BuiltIn
}  // namespace Lady
