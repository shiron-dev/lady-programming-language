#ifndef SRC_LADY_SCOPE_OBJ_H_
#define SRC_LADY_SCOPE_OBJ_H_

#include <map>
#include <string>

#include "lady_obj.h"

namespace Lady {
class ScopeObj {
 public:
  std::map<std::string, LadyObject*> local_obj_list;
  ~ScopeObj();
};
}  // namespace Lady

#endif  // SRC_LADY_SCOPE_OBJ_H_
