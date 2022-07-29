#include "utility.h"

namespace utility {
bool is_num(std::string str) {
  if (str == "") {
    return false;
  }
  for (size_t i = 0; i < str.length(); i++) {
    if ('0' <= str[i] && str[i] <= '9') {
      continue;
    }
    if (str[i] == '.') {
      continue;
    }
    return false;
  }
  return true;
}

}  // namespace utility
