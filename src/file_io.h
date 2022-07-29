#ifndef SRC_FILE_IO_H_
#define SRC_FILE_IO_H_

#include <string>

namespace file_io {
std::string get_file_data(std::string url);
std::string remove_eof(std::string str);
}  // namespace file_io

#endif  // SRC_FILE_IO_H_
