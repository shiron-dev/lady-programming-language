#ifndef SRC_LADY_BUILTIN_BUILTIN_FUNC_H_
#define SRC_LADY_BUILTIN_BUILTIN_FUNC_H_

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "../func.h"

namespace Lady {
namespace BuiltIn {
enum BuiltInFuncType { NONE, PRINT };
class LadyBuiltInFuncPrint : public LadyFuncObject {
 public:
  LadyBuiltInFuncPrint();
  ~LadyBuiltInFuncPrint();
  std::vector<LadyObject *> run_func(LadyObject *args);
};
LadyFuncObject *get_lady_builtin_func(BuiltInFuncType func_type);
BuiltInFuncType get_builtin_func_type_by_name(std::string name);
}  // namespace BuiltIn
}  // namespace Lady

#endif  // SRC_LADY_BUILTIN_BUILTIN_FUNC_H_
