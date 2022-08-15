#ifndef SRC_TOKENIZER_TOKENIZER_H_
#define SRC_TOKENIZER_TOKENIZER_H_

#include <stack>
#include <string>
#include <utility>
#include <vector>

#include "bnf_token.h"

namespace Tokenizer {
struct CodePlace {
  std::string file_name = "";
  int line_no = -1;
  int line_str_no = 1;
};
struct TokenObj {
  TokenType type = EOF_TOKEN;
  std::string op;
  int indent_no;
  CodePlace code_place;
};

class Tokenizer {
 private:
  std::string code_str;
  std::string file_name;
  std::vector<std::pair<bool, TokenObj>> split_vector;
  std::vector<TokenObj> token_vector;
  size_t current_token_it = 0;
  void split_code_by_token_type(TokenType t_type);
  void pre_split(int line_type = 0);

 public:
  explicit Tokenizer(std::string code_str = "", std::string file_name = "");
  void split_token();
  bool consume(TokenType type);
  bool while_token_before(TokenType type);
  TokenObj get_last_token(bool can_space = false);
  TokenObj get_token_at_by_current(size_t it);
  void token_it_back();
  TokenObj get_code_place_as_token();
  size_t get_tokenizer_it();
  void set_tokenizer_it(size_t it);
};
}  // namespace Tokenizer

#endif  // SRC_TOKENIZER_TOKENIZER_H_
