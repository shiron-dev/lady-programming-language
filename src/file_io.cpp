#include "file_io.h"

#include <fstream>
#include <iostream>

namespace file_io {
std::string get_file_data(std::string url) {
  std::ifstream ifs(url);
  std::string str;
  std::string ret = "";

  if (ifs.fail()) {
    throw;
  }
  while (getline(ifs, str)) {
    if (ret != "") {
      ret += "\n";
    }
    ret += str;
  }
  return remove_eof(ret);
}
std::string remove_eof(std::string str) {
  size_t it = str.find(EOF);
  return str.substr(0, it - 1);
}
}  // namespace file_io
