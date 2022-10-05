#include "tokenizer.h"

#include <iostream>

using namespace utility;

namespace Tokenizer {
Tokenizer::Tokenizer(std::string code_str, std::string file_name)
    : code_str(code_str), file_name(file_name) {
  split_token();
  /*
    for (TokenObj token : token_vector) {
      std::cout << get_operator_from_type(token.type) << "<:::::::::>" <<
    token.op
                << "|\t" << token.code_place.file_name << ":"
                << token.code_place.line_no << ":" <<
    token.code_place.line_str_no
                << std::endl;
    }
    */
}

void Tokenizer::split_code_by_token_type(TokenType t_type) {
  std::string op = get_operator_from_type(t_type);

  std::vector<std::pair<bool, TokenObj>> s_vector = split_vector;
  split_vector.clear();
  for (std::pair<bool, TokenObj> s_token : s_vector) {
    if (!s_token.first) {
      split_vector.push_back(s_token);
      continue;
    }
    std::string str = s_token.second.op;
    while (true) {
      size_t it = str.find(op);
      if (it == std::string::npos || !(op.length() <= str.length())) {
        break;
      }
      CodePlace code_place = s_token.second.code_place;
      code_place.line_str_no += it;
      if (str.length() == op.length()) {
        split_vector.push_back(
            {false,
             TokenObj{t_type, str, s_token.second.indent_no, code_place}});
        str = "";
        break;
      }
      if (it == 0) {
        split_vector.push_back(
            {false, TokenObj{t_type, str.substr(it, op.length()),
                             s_token.second.indent_no, code_place}});
        str = str.substr(op.length());
      } else {
        split_vector.push_back(
            {true,
             TokenObj{s_token.second.type, str.substr(0, it),
                      s_token.second.indent_no, s_token.second.code_place}});
        split_vector.push_back(
            {false, TokenObj{t_type, str.substr(it, op.length()),
                             s_token.second.indent_no, code_place}});
        str = str.substr(it + op.length());
      }
      s_token.second.code_place.line_str_no =
          code_place.line_str_no + op.length();
    }
    if (str != "") {
      split_vector.push_back(
          {true, TokenObj{s_token.second.type, str, s_token.second.indent_no,
                          s_token.second.code_place}});
    }
  }
}

void Tokenizer::pre_split(int line_type) {
  std::string op = "";
  switch (line_type) {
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

  std::string str = code_str;
  int line_no = 0;
  split_vector.clear();
  while (true) {
    line_no++;

    size_t it = str.find(op);
    if (it == std::string::npos) {
      break;
    }
    split_vector.push_back({true, TokenObj{ANY_TOKEN, str.substr(0, it), 0,
                                           CodePlace{file_name, line_no, 1}}});
    split_vector.push_back(
        {false, TokenObj{NEW_LINE_TOKEN, str.substr(it, op.length()), 0,
                         CodePlace{file_name, line_no, 1}}});
    str = str.substr(it + op.length());
  }
  split_vector.push_back(
      {true, TokenObj{ANY_TOKEN, str, 0, CodePlace{file_name, line_no, 1}}});
  if (1 >= split_vector.size() && line_type < 2) {
    pre_split(line_type + 1);
    return;
  }

  // インデント解析
  for (size_t i = 0; i < split_vector.size(); i++) {
    int indent_no = 0;
    size_t j = 0;
    while (j < split_vector[i].second.op.length() &&
           split_vector[i].second.op[j] == ' ') {
      indent_no++;
      j++;
    }
    split_vector[i].second.indent_no = indent_no;
    split_vector[i].second.op = split_vector[i].second.op.substr(j);
  }
}

void Tokenizer::split_token() {
  // コードの位置情報保持のために先に行で分割する
  pre_split();

  const TokenType split_token_array[] = {
      COMMENT_OP_TOKEN,      ADD_OP_TOKEN,        SUB_OP_TOKEN,
      MUL_OP_TOKEN,          DIV_OP_TOKEN,        MOD_OP_TOKEN,
      BRACKETS_L_OP_TOKEN,   BRACKETS_R_OP_TOKEN, COMMA_OP_TOKEN,
      DOUBLE_QUOTE_OP_TOKEN, EQ_OP_TOKEN,         LT_OP_TOKEN,
      GT_OP_TOKEN,           EX_OP_TOKEN,         QU_OP_TOKEN,
      OR_OP_TOKEN,           AND_OP_TOKEN,        SECTION_OP_TOKEN,
      COLON_OP_TOKEN,        DOT_OP_TOKEN,        SPACE_TOKEN};
  for (TokenType t_type : split_token_array) {
    split_code_by_token_type(t_type);
  }
  for (std::pair<bool, TokenObj> split_token : split_vector) {
    token_vector.push_back(split_token.second);
  }

  token_vector.push_back(TokenObj{EOF_TOKEN});
}

bool Tokenizer::consume(TokenType type) {
  if (token_vector.size() == 0 || current_token_it >= token_vector.size()) {
    printf("tokenizer consume error");
    throw;
  }
  while (token_vector[current_token_it].type == SPACE_TOKEN) {
    current_token_it++;
  }
  if (token_vector[current_token_it].type == type) {
    current_token_it++;
    return true;
  } else {
    return false;
  }
  if (type != NEW_LINE_TOKEN) {
    std::cout << "CONSUME ERROR" << std::endl;
  }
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

TokenObj Tokenizer::get_last_token(bool can_space) {
  size_t i = 0;
  if (!can_space) {
    while (token_vector[current_token_it - 1 - i].type == SPACE_TOKEN) {
      i++;
    }
  }
  return token_vector[current_token_it - 1 - i];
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

void Tokenizer::token_it_back() {
  current_token_it--;
  while (token_vector[current_token_it].type == SPACE_TOKEN) {
    current_token_it--;
  }
}

TokenObj Tokenizer::get_code_place_as_token() {
  TokenObj ret = token_vector[current_token_it];
  ret.op = "";
  return ret;
}

size_t Tokenizer::get_tokenizer_it() { return current_token_it; }
void Tokenizer::set_tokenizer_it(size_t it) { current_token_it = it; }

}  // namespace Tokenizer
