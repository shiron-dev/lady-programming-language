#include "file_io.h"

#include <fstream>
#include <iostream>

namespace file_io {
std::string get_file_data(char *url) {
  std::ifstream ifs(url);
  std::string str;
  std::string ret = "";

  if (ifs.fail()) {
    throw;
  }
  while (getline(ifs, str)) {
    ret += str + "\n";
  }
  return ret;
}
}  // namespace file_io
