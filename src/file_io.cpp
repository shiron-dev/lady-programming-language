#include <fstream>
#include <iostream>

#include "file_io.h"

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
  return str;
}
}  // namespace file_io
