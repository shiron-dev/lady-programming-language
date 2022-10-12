#ifndef SRC_COMMON_UTILITY_H_
#define SRC_COMMON_UTILITY_H_

#include <map>
#include <string>

namespace utility {
struct CodePlace {
  std::string file_name = "";
  int line_no = -1;
  int line_str_no = 1;
  CodePlace() {}
  CodePlace(std::string file_name, int line_no, int line_str_no)
      : file_name(file_name), line_no(line_no), line_str_no(line_str_no) {}
};
bool is_num(std::string str);

template <typename T, typename U>
bool has_in_map(const std::map<T, U>& map, T key) {
  return map.count(key) != 0;
}
}  // namespace utility

#endif  // SRC_COMMON_UTILITY_H_
