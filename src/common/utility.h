#ifndef SRC_COMMON_UTILITY_H_
#define SRC_COMMON_UTILITY_H_

#include <map>
#include <string>

namespace utility {
bool is_num(std::string str);

template <typename T, typename U>
bool has_in_map(const std::map<T, U>& map, T key) {
  return map.count(key) != 0;
}
}  // namespace utility

#endif  // SRC_COMMON_UTILITY_H_
