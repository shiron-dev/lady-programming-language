#include "namespace.h"

#include <utility>

namespace Lady {
NameSpaceObj::~NameSpaceObj() {
  for (std::pair<const std::string, LadyObject*> obj : obj_list) {
    delete obj.second;
  }
}
}  // namespace Lady
