#ifndef SRC_COMMAND_H_
#define SRC_COMMAND_H_

#include <map>
#include <string>
#include <utility>

namespace Command {
enum OptionType { DISPLAY_AST, NOT_EXECUTOR, FILE_NAME, NOT_FOUND };

std::map<OptionType, std::string> get_command_option_map(int argc,
                                                         char* argv[]);
}  // namespace Command

#endif  // SRC_COMMAND_H_
