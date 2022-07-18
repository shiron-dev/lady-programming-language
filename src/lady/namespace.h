#ifndef SRC_LADY_NAMESPACE_H_
#define SRC_LADY_NAMESPACE_H_

#include <map>
#include <string>

#include "lady_obj.h"

namespace Lady {
class NameSpaceObj {
 public:
  std::map<std::string, LadyObject*> obj_list;
  ~NameSpaceObj();
};
}  // namespace Lady

#endif  // SRC_LADY_NAMESPACE_H_
