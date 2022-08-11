#include "command.h"

namespace Command {
std::map<OptionType, std::string> get_command_option_map(int argc,
                                                         char* argv[]) {
  std::map<OptionType, std::string> ret;
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-' && argv[i][1] != '\0') {
      int j = argv[i][1] == '-' ? 1 : 0;
      std::string option_name = "";
      std::string option_value = "";
      while (argv[i][++j] != '\0') {
        if (option_value != "" || (1 < j && argv[i][j - 1] == '=')) {
          option_value += argv[i][j];
        } else {
          option_name += argv[i][j];
        }
      }

      OptionType option_type = NOT_FOUND;
      if (option_name == "ast") {
        option_type = DISPLAY_AST;
      }
      if (option_name == "ast-only") {
        option_type = DISPLAY_AST;
        ret[NOT_EXECUTOR] = option_value;
      }
      if (option_name == "not-run") {
        option_type = NOT_EXECUTOR;
      }

      ret[option_type] = option_value;
    } else {
      ret[FILE_NAME] = std::string(argv[i]);
    }
  }
  return ret;
}
}  // namespace Command
