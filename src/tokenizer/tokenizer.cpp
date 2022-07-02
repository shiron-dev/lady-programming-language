#include "tokenizer.h"

#include <iostream>

namespace tokenizer {
Tokenizer::Tokenizer(std::string code_str) : code_str(code_str) {
  token_vector.push_back(code_str);
}

bool Tokenizer::consume(std::string op) {
  if (token_vector.size() == 0) {
    return false;
  }
  const std::string top_token = token_vector.back();
  size_t op_p = 0;
  size_t skip_length = 0;
  for (size_t i = 0; i < op.length() + skip_length; i++) {
    if (top_token[i] == ' ') {
      skip_length++;
      continue;
    }
    if (top_token[i] == op[op_p]) {
      op_p++;
      if (op_p == op.length()) {
        break;
      }
    }
  }
  if (op_p == op.length()) {
    token_vector.pop_back();
    token_vector.push_back(top_token.substr(skip_length, op.length() + 1));
    token_vector.push_back(top_token.substr(skip_length + op.length() + 1));
    return true;
  }
  return false;
}
}  // namespace tokenizer
