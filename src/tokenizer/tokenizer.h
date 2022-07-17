#ifndef SRC_TOKENIZER_TOKENIZER_H_
#define SRC_TOKENIZER_TOKENIZER_H_

#include <stack>
#include <string>
#include <vector>

#include "bnf_token.h"

namespace Tokenizer {
struct TokenObj {
  TokenType type;
  std::string op;
};

class Tokenizer {
 private:
  std::string code_str;
  std::vector<TokenObj> token_vector;
  size_t current_token_it = 0;
  void split_code_by_token_type(TokenType t_type, int new_line = 0);

 public:
  explicit Tokenizer(std::string code_str = "");
  void split_token();
  bool consume(TokenType type);
  bool while_token_before(TokenType type);
  TokenObj get_last_token();
  TokenObj get_token_at_by_current(size_t it);
  void token_it_back();
};
}  // namespace Tokenizer

#endif  // SRC_TOKENIZER_TOKENIZER_H_
