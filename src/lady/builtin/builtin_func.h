#ifndef SRC_LADY_BUILTIN_BUILTIN_FUNC_H_
#define SRC_LADY_BUILTIN_BUILTIN_FUNC_H_

#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include "../func.h"
#include "../scope_obj.h"

namespace Lady {
namespace BuiltIn {
class LadyBuiltInFuncPrint : public LadyFuncObject {
 public:
  LadyObject *run_func(LadyObject *args) const;
};
class LadyBuiltInFuncInput : public LadyFuncObject {
 public:
  LadyObject *run_func(LadyObject *args) const;
};
class LadyBuiltInFuncCastToNum : public LadyFuncObject {
 public:
  LadyObject *run_func(LadyObject *args) const;
};
class LadyBuiltInFuncCastToString : public LadyFuncObject {
 public:
  LadyObject *run_func(LadyObject *args) const;
};
ScopeObj get_builtin_func_scope();
}  // namespace BuiltIn
}  // namespace Lady

#endif  // SRC_LADY_BUILTIN_BUILTIN_FUNC_H_
