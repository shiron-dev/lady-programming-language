#ifndef SRC_TOKENIZER_BNF_TOKEN_H_
#define SRC_TOKENIZER_BNF_TOKEN_H_

#include <string>

namespace Tokenizer {
enum TokenType {
  COMMENT_OP_TOKEN,
  ADD_OP_TOKEN,
  SUB_OP_TOKEN,
  MUL_OP_TOKEN,
  DIV_OP_TOKEN,
  BRACKETS_L_OP_TOKEN,
  BRACKETS_R_OP_TOKEN,
  COMMA_OP_TOKEN,
  DOUBLE_QUOTE_OP_TOKEN,
  VARIABLE_OP_TOKEN,
  EQ_OP_TOKEN,
  LT_OP_TOKEN,
  GT_OP_TOKEN,
  EX_OP_TOKEN,
  IF_OP_TOKEN,
  COLON_OP_TOKEN,
  ELSE_OP_TOKEN,
  SPACE_TOKEN,
  NEW_LINE_TOKEN,
  ANY_TOKEN
};
std::string get_operator_from_type(TokenType op_type);
}  // namespace Tokenizer

#endif  // SRC_TOKENIZER_BNF_TOKEN_H_
