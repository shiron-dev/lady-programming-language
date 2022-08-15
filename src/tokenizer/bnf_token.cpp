#include "bnf_token.h"

namespace Tokenizer {
std::string get_operator_from_type(TokenType op_type) {
  switch (op_type) {
    case COMMENT_OP_TOKEN:
      return "//";
    case ADD_OP_TOKEN:
      return "+";
    case SUB_OP_TOKEN:
      return "-";
    case MUL_OP_TOKEN:
      return "*";
    case DIV_OP_TOKEN:
      return "/";
    case MOD_OP_TOKEN:
      return "%";
    case BRACKETS_L_OP_TOKEN:
      return "(";
    case BRACKETS_R_OP_TOKEN:
      return ")";
    case COMMA_OP_TOKEN:
      return ",";
    case DOUBLE_QUOTE_OP_TOKEN:
      return "\"";
    case EQ_OP_TOKEN:
      return "=";
    case LT_OP_TOKEN:
      return "<";
    case GT_OP_TOKEN:
      return ">";
    case EX_OP_TOKEN:
      return "!";
    case QU_OP_TOKEN:
      return "?";
    case OR_OP_TOKEN:
      return "|";
    case AND_OP_TOKEN:
      return "&";
    case SECTION_OP_TOKEN:
      return "...";
    case COLON_OP_TOKEN:
      return ":";
    case DOT_OP_TOKEN:
      return ".";
    case SPACE_TOKEN:
      return " ";
    case NEW_LINE_TOKEN:
    case ANY_TOKEN:
    case EOF_TOKEN:
    default:
      return "";
  }
}
}  // namespace Tokenizer
