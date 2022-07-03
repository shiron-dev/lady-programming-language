#include "bnf_token.h"

namespace Tokenizer {
std::string get_operator_from_type(TokenType op_type) {
  switch (op_type) {
    case ADD_OP_TOKEN:
      return "+";
    case SUB_OP_TOKEN:
      return "-";
    case MUL_OP_TOKEN:
      return "*";
    case DIV_OP_TOKEN:
      return "/";
    default:
      return "";
  }
}
}  // namespace Tokenizer
