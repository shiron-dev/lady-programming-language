#include "tokenizer.h"

#include <iostream>

namespace Tokenizer {
Tokenizer::Tokenizer(std::string code_str) : code_str(code_str) {
  split_token();
  /*
  for (TokenObj token : token_vector) {
    std::cout << get_operator_from_type(token.type) << "<:::::::::>" << token.op
              << std::endl;
  }
  */
}

void Tokenizer::split_code_by_token_type(TokenType t_type, int new_line) {
  size_t last_vector_size = token_vector.size();
  std::string op = get_operator_from_type(t_type);
  if (t_type == NEW_LINE_TOKEN) {
    switch (new_line) {
      case 0:
        op = "\r\n";
        break;
      case 1:
        op = "\r";
        break;
      case 2:
        op = "\n";
        break;
    }
  }
  std::vector<TokenObj> t_vector = token_vector;
  token_vector.clear();
  for (TokenObj token : t_vector) {
    std::string str = token.op;
    while (true) {
      size_t it = str.find(op);
      if (it == std::string::npos || !(op.length() <= str.length())) {
        break;
      }
      if (str.length() == op.length()) {
        token_vector.push_back(TokenObj{t_type, str});
        str = "";
        break;
      }
      if (it == 0) {
        token_vector.push_back(TokenObj{t_type, str.substr(it, op.length())});
        str = str.substr(op.length());
      } else {
        token_vector.push_back(TokenObj{token.type, str.substr(0, it)});
        token_vector.push_back(TokenObj{t_type, str.substr(it, op.length())});
        str = str.substr(it + op.length());
      }
    }
    if (str != "") {
      token_vector.push_back(TokenObj{token.type, str});
    }
  }
  if (t_type == NEW_LINE_TOKEN && last_vector_size == token_vector.size() &&
      new_line < 2) {
    split_code_by_token_type(t_type, new_line + 1);
  }
}

void Tokenizer::split_token() {
  token_vector.push_back(TokenObj{ANY_TOKEN, code_str});
  const TokenType split_token_array[] = {
      ADD_OP_TOKEN,   SUB_OP_TOKEN,          MUL_OP_TOKEN,
      DIV_OP_TOKEN,   BRACKETS_L_OP_TOKEN,   BRACKETS_R_OP_TOKEN,
      COMMA_OP_TOKEN, DOUBLE_QUOTE_OP_TOKEN, SPACE_TOKEN,
      NEW_LINE_TOKEN};
  for (TokenType t_type : split_token_array) {
    split_code_by_token_type(t_type);
  }
}

bool Tokenizer::consume(TokenType type) {
  if (token_vector.size() == 0 || current_token_it >= token_vector.size()) {
    return false;
  }
  if (get_operator_from_type(type) != "" || type == ANY_TOKEN) {
    while (token_vector[current_token_it].type == SPACE_TOKEN ||
           token_vector[current_token_it].type == NEW_LINE_TOKEN) {
      current_token_it++;
    }
    if (token_vector[current_token_it].type == type) {
      current_token_it++;
      return true;
    } else {
      return false;
    }
  }
  std::cout << "CONSUME ERROR" << std::endl;
  return false;
}
bool Tokenizer::while_token_before(TokenType type) {
  if (token_vector.size() == 0 || current_token_it >= token_vector.size()) {
    return false;
  }
  if (token_vector[current_token_it].type == type) {
    return false;
  }
  current_token_it++;
  return true;
}

TokenObj Tokenizer::get_last_token() {
  return token_vector[current_token_it - 1];
}
TokenObj Tokenizer::get_token_at_by_current(size_t it) {
  size_t c = 0;
  size_t i = 0;
  size_t add_value = it < 0 ? 1 : -1;
  while (true) {
    if (it == c) {
      break;
    }
    i += add_value;
    if (token_vector[current_token_it + i].type != SPACE_TOKEN) {
      c += add_value;
    }
  }
  return token_vector[current_token_it + i];
}

void Tokenizer::token_it_back() { current_token_it--; }

}  // namespace Tokenizer
