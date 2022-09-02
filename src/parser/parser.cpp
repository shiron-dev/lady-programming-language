#include "parser.h"

#include <cstring>
#include <iostream>
#include <utility>

#include "../common/utility.h"

#define BOOL_TRUE_LITERAL_OP "true"
#define BOOL_FALSE_LITERAL_OP "false"

namespace Parser {
void print_node(const Node* current_node, int deep) {
  std::string nest_str = "";
  for (int i = 0; i < deep; i++) {
    nest_str += "|";
  }
  printf("%s", nest_str.c_str());
  if (current_node->children.size() != 0) {
    printf("^");
  }
  printf("\t%s\t%s", current_node->token.op.c_str(),
         get_str_from_node_type(current_node->type).c_str());
  if (current_node->token.code_place.line_no != -1) {
    printf("\t\t%s:%d:%d\t(%d)",
           current_node->token.code_place.file_name.c_str(),
           current_node->token.code_place.line_no,
           current_node->token.code_place.line_str_no,
           current_node->token.indent_no);
  }
  printf("\n");
  if (current_node->children.size() != 0) {
    for (Node* c_node : current_node->children) {
      print_node(c_node, deep + 1);
    }
  }
}

Parser::Parser(Tokenizer::Tokenizer tokenizer) : tokenizer(tokenizer) {}

Node* Parser::get_parse_node() { return translation_unit(); }

Node* Parser::create_node_by_lr(NodeType type, Node* left, Node* right) {
  Node* node = new Node(type);
  node->token.code_place = Tokenizer::CodePlace();
  if (left == nullptr || right == nullptr) {
    return nullptr;
  }
  node->is_lr = true;
  node->children.push_back(left);
  node->children.push_back(right);

  return node;
}

Node* Parser::translation_unit() {
  Node* node = new Node(TRANSLATION_UNIT);
  node->children.push_back(scope_unit());
  return node;
}
Node* Parser::scope_unit() {
  Node* node = new Node(SCOPE_UNIT);
  int indent_no = -1;
  while (!tokenizer.consume(Tokenizer::EOF_TOKEN)) {
    while (tokenizer.consume(Tokenizer::NEW_LINE_TOKEN))
      ;
    if (indent_no == -1) {
      indent_no = tokenizer.get_token_at_by_current(0).indent_no;
    }
    if (tokenizer.get_token_at_by_current(0).indent_no < indent_no) {
      break;
    }
    node->children.push_back(statement());
  }
  if (tokenizer.get_last_token().type == Tokenizer::EOF_TOKEN) {
    tokenizer.token_it_back();
  }
  return node;
}
Node* Parser::statement() {
  Node* node = new Node(STATEMENT);
  Node* c_node = selection_statement();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  c_node = iteration_statement();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  c_node = jump_statement();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  c_node = expression_statement();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  return node;
}
Node* Parser::expression_statement() {
  Node* node = new Node(EXPRESSION_STATEMENT);
  Node* c_node = external_declaration();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  c_node = expression();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  delete node;
  return nullptr;
}
Node* Parser::selection_statement() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    if (tokenizer.get_last_token().op == "if") {
      Node* node = new Node(SELECTION_STATEMENT);
      node->token = tokenizer.get_last_token();
      if (!tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
        delete node;
        throw;
      }
      node->children.push_back(expression());
      if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN) ||
          !tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
        print_node(node);
        delete node;
        throw;
      }
      node->children.push_back(scope_unit());
      if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
        if (tokenizer.get_last_token().op == "else") {
          if (!tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
            node->children.push_back(selection_statement());
          } else {
            node->children.push_back(scope_unit());
          }
        } else {
          tokenizer.token_it_back();
        }
      }
      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return nullptr;
}
Node* Parser::iteration_statement() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    if (tokenizer.get_last_token().op == "while") {
      Node* node = new Node(ITERATION_STATEMENT);
      node->token = tokenizer.get_last_token();
      if (!tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
        delete node;
        throw;
      }
      node->children.push_back(expression());
      if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN) ||
          !tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
        delete node;
        throw;
      }
      node->children.push_back(scope_unit());
    } else if (tokenizer.get_last_token().op == "for") {
      Node* node = new Node(ITERATION_STATEMENT);
      node->token = tokenizer.get_last_token();
      if (!tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
        delete node;
        throw;
      }
      node->children.push_back(identifier());
      if (!tokenizer.consume(Tokenizer::ANY_TOKEN) ||
          tokenizer.get_last_token().op != "in") {
        delete node;
        throw;
      }
      node->children.push_back(expression());
      if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN) ||
          !tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
        print_node(node);
        delete node;
        throw;
      }
      node->children.push_back(scope_unit());
      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return nullptr;
}
Node* Parser::jump_statement() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    if (tokenizer.get_last_token().op == "return") {
      Node* node = new Node(JUMP_STATEMENT);
      node->token = tokenizer.get_last_token();
      node->children.push_back(expression());
      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return nullptr;
}
Node* Parser::expression() {
  Node* node = new Node(EXPRESSION);
  Node* c_node = assignment_expression();
  node->token = tokenizer.get_last_token();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  size_t tokenizer_it = tokenizer.get_tokenizer_it();
  c_node = section_expression();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  tokenizer.set_tokenizer_it(tokenizer_it);
  c_node = conditional_expression();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  tokenizer.set_tokenizer_it(tokenizer_it);

  delete node;
  return nullptr;
}
Node* Parser::external_declaration() {
  Node* node = new Node(EXTERNAL_DECLARATION);
  Node* c_node = function_definition();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  c_node = variable_declaration();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  delete node;
  return nullptr;
}
Node* Parser::assignment_expression() {
  size_t tokenizer_it = tokenizer.get_tokenizer_it();
  Node* l_node = postfix_expression();
  if (l_node == nullptr) {
    return nullptr;
  }
  Tokenizer::TokenObj token;
  if (tokenizer.consume(Tokenizer::MUL_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::DIV_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::MOD_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::ADD_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::SUB_OP_TOKEN)) {
    if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
      token = tokenizer.get_last_token();
    } else {
      tokenizer.get_last_token();
      delete l_node;
      tokenizer.set_tokenizer_it(tokenizer_it);
      return nullptr;
    }
  } else {
    delete l_node;
    tokenizer.set_tokenizer_it(tokenizer_it);
    return nullptr;
  }
  Node* r_node = expression();
  if (r_node == nullptr) {
    delete l_node;
    tokenizer.set_tokenizer_it(tokenizer_it);
    return nullptr;
  }
  Node* node = create_node_by_lr(ASSIGNMENT_EXPRESSION, l_node, r_node);
  node->token = token;
  return node;
}
Node* Parser::section_expression() {
  size_t tokenizer_it = tokenizer.get_tokenizer_it();
  Node* l_node = conditional_expression();
  if (l_node == nullptr) {
    return nullptr;
  }
  Tokenizer::TokenObj token;
  if (tokenizer.consume(Tokenizer::SECTION_OP_TOKEN)) {
    token = tokenizer.get_last_token();
  } else {
    delete l_node;
    tokenizer.set_tokenizer_it(tokenizer_it);
    return nullptr;
  }
  Node* r_node = conditional_expression();
  if (r_node == nullptr) {
    delete l_node;
    tokenizer.set_tokenizer_it(tokenizer_it);
    return nullptr;
  }
  Node* node = create_node_by_lr(SECTION_EXPRESSION, l_node, r_node);
  node->token = token;
  return node;
}
Node* Parser::conditional_expression() {
  Node* node = logical_or_expression();
  if (tokenizer.get_last_token().type == Tokenizer::QU_OP_TOKEN) {
    Node* c_node = node;
    node = new Node(CONDITIONAL_EXPRESSION);
    node->token = tokenizer.get_last_token();
    node->children.push_back(c_node);
    node->children.push_back(expression());
    node->children.push_back(expression());
  }
  return node;
}
Node* Parser::logical_or_expression() {
  Node* node = logical_and_expression();
  if (tokenizer.consume(Tokenizer::OR_OP_TOKEN)) {
    if (tokenizer.consume(Tokenizer::OR_OP_TOKEN)) {
      node = create_node_by_lr(LOGICAL_OR_EXPRESSION, node,
                               logical_or_expression());
      node->token = tokenizer.get_last_token();
    } else {
      tokenizer.token_it_back();
    }
  }
  return node;
}
Node* Parser::logical_and_expression() {
  Node* node = equality_expression();
  if (tokenizer.consume(Tokenizer::AND_OP_TOKEN)) {
    if (tokenizer.consume(Tokenizer::AND_OP_TOKEN)) {
      node = create_node_by_lr(LOGICAL_AND_EXPRESSION, node,
                               logical_and_expression());
      node->token = tokenizer.get_last_token();
    } else {
      tokenizer.token_it_back();
    }
  }
  return node;
}
Node* Parser::equality_expression() {
  Node* node = relational_expression();
  if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::EX_OP_TOKEN)) {
    if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
      Tokenizer::TokenObj token = tokenizer.get_token_at_by_current(-1);
      token.op += tokenizer.get_last_token().op;
      Node* c_node = equality_expression();
      node = create_node_by_lr(EQUALITY_EXPRESSION, node, c_node);
      node->token = token;
    } else {
      tokenizer.token_it_back();
    }
  }
  return node;
}
Node* Parser::relational_expression() {
  Node* node = additive_expression();
  if (tokenizer.consume(Tokenizer::LT_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::GT_OP_TOKEN)) {
    if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
      node = create_node_by_lr(RELATIONAL_EXPRESSION, node,
                               relational_expression());
      node->token = tokenizer.get_token_at_by_current(-2);
      node->token.op +=
          Tokenizer::get_operator_from_type(Tokenizer::EQ_OP_TOKEN);
    } else {
      node = create_node_by_lr(RELATIONAL_EXPRESSION, node,
                               relational_expression());
      node->token = tokenizer.get_last_token();
    }
  }
  return node;
}
Node* Parser::additive_expression() {
  Node* node = multiplicative_expression();
  if (tokenizer.consume(Tokenizer::ADD_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::SUB_OP_TOKEN)) {
    Tokenizer::TokenObj token = tokenizer.get_last_token();
    node = create_node_by_lr(ADDITIVE_EXPRESSION, node, additive_expression());
    node->token = token;
  }
  return node;
}
Node* Parser::multiplicative_expression() {
  Node* node = postfix_expression();
  if (tokenizer.consume(Tokenizer::MUL_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::DIV_OP_TOKEN) ||
      tokenizer.consume(Tokenizer::MOD_OP_TOKEN)) {
    Tokenizer::TokenObj token = tokenizer.get_last_token();
    node = create_node_by_lr(MULTIPLICATIVE_EXPRESSION, node,
                             multiplicative_expression());
    node->token = token;
  }
  return node;
}
Node* Parser::postfix_expression() {
  Node* node = call_expression();
  if (tokenizer.consume(Tokenizer::ADD_OP_TOKEN)) {
    if (tokenizer.consume(Tokenizer::ADD_OP_TOKEN)) {
      node = create_node_by_lr(POSTFIX_EXPRESSION, node, postfix_expression());
      node->token = tokenizer.get_token_at_by_current(-2);
      node->token.op +=
          Tokenizer::get_operator_from_type(Tokenizer::ADD_OP_TOKEN);
    } else {
      tokenizer.token_it_back();
    }
  }
  if (tokenizer.consume(Tokenizer::SUB_OP_TOKEN)) {
    if (tokenizer.consume(Tokenizer::SUB_OP_TOKEN)) {
      node = create_node_by_lr(POSTFIX_EXPRESSION, node, postfix_expression());
      node->token = tokenizer.get_token_at_by_current(-2);
      node->token.op +=
          Tokenizer::get_operator_from_type(Tokenizer::SUB_OP_TOKEN);
    } else {
      tokenizer.token_it_back();
    }
  }
  return node;
}
Node* Parser::call_expression() {
  // WARNING:不安
  Node* node = primary_expression();
  if (node == nullptr) {
    node = identifier();
  }
  while (true) {
    if (tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
      Node* c_node = node;
      node = new Node(CALL_EXPRESSION);
      node->token = tokenizer.get_last_token();
      node->children.push_back(c_node);
      node->children.push_back(parameter_list());
      if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
        throw;
      }
    } else {
      break;
    }
  }
  return node;
}
Node* Parser::primary_expression() {
  Node* node = new Node(PRIMARY_EXPRESSION);
  if (tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
    node->token = tokenizer.get_last_token();
    node->children.push_back(expression());
    if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
      throw;
    }
    return node;
  }
  Node* c_node = constant();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  c_node = comment();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }

  delete node;
  return nullptr;
}
Node* Parser::parameter_list() {
  Node* node = new Node(PARAMETER_LIST);
  while (true) {
    Node* c_node = parameter();
    if (c_node != nullptr) {
      node->children.push_back(c_node);
    }
    if (!tokenizer.consume(Tokenizer::COMMA_OP_TOKEN)) {
      break;
    }
  }
  return node;
}
Node* Parser::parameter() {
  Node* node = new Node(PARAMETER);
  size_t tokenizer_it = tokenizer.get_tokenizer_it();
  Node* c_node = identifier();
  if (c_node != nullptr && tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
    node->token = tokenizer.get_last_token();
    node->children.push_back(c_node);
    node->children.push_back(expression());
  } else {
    if (c_node != nullptr) {
      delete c_node;
      tokenizer.set_tokenizer_it(tokenizer_it);
    }
    c_node = expression();
    if (c_node == nullptr) {
      delete c_node;
      delete node;
      return nullptr;
    }
    node->token = tokenizer.get_last_token();
    node->children.push_back(c_node);
  }
  return node;
}
Node* Parser::identifier() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    Node* node = new Node(IDENTIFIER);
    node->token = tokenizer.get_last_token();
    return node;
  }
  return nullptr;
}
Node* Parser::constant() {
  Node* node = new Node(CONSTANT);
  Node* c_node = number_constant();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  c_node = string_constant();
  if (c_node != nullptr) {
    node->children.push_back(c_node);
    return node;
  }
  return nullptr;
}
Node* Parser::comment() {
  if (tokenizer.consume(Tokenizer::COMMENT_OP_TOKEN)) {
    Node* node = new Node(COMMENT);
    node->token = tokenizer.get_last_token();
    node->token.op = "";
    while (tokenizer.while_token_before(Tokenizer::NEW_LINE_TOKEN)) {
      node->token.op += tokenizer.get_last_token().op;
    }
    return node;
  }
  return nullptr;
}
Node* Parser::number_constant() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    Tokenizer::TokenObj token = tokenizer.get_last_token();
    if (utility::is_num(token.op)) {
      Node* node = new Node(NUMBER_CONSTANT);
      node->token = token;
      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return nullptr;
}
Node* Parser::string_constant() {
  if (tokenizer.consume(Tokenizer::DOUBLE_QUOTE_OP_TOKEN)) {
    Node* node = new Node(STRING_CONSTANT);
    node->token = tokenizer.get_last_token();
    node->token.op = "";
    while (tokenizer.while_token_before(Tokenizer::DOUBLE_QUOTE_OP_TOKEN)) {
      node->token.op += tokenizer.get_last_token(true).op;
    }
    if (!tokenizer.consume(Tokenizer::DOUBLE_QUOTE_OP_TOKEN)) {
      throw;
    }
    return node;
  }
  return nullptr;
}
Node* Parser::function_definition() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    if (tokenizer.get_last_token().op == "fun") {
      Node* node = new Node(FUNCTION_DEFINITION);
      node->token = tokenizer.get_last_token();
      node->children.push_back(identifier());
      if (!tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
        delete node;
        throw;
      }
      node->children.push_back(parameter_type_list());
      if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN) ||
          !tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
        delete node;
        throw;
      }
      node->children.push_back(scope_unit());
      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return nullptr;
}
Node* Parser::parameter_type_list() {
  Node* node = new Node(PARAMETER_LIST);
  while (true) {
    Node* c_node = parameter_type();
    if (c_node != nullptr) {
      node->children.push_back(c_node);
    }
    if (!tokenizer.consume(Tokenizer::COMMA_OP_TOKEN)) {
      break;
    }
  }
  return node;
}
Node* Parser::parameter_type() {
  Node* node = new Node(PARAMETER_TYPE);
  if (tokenizer.consume(Tokenizer::SECTION_OP_TOKEN)) {
    node->token = tokenizer.get_last_token();
    return node;
  }
  Node* c_node = variable_declaration();
  if (c_node == nullptr) {
    return nullptr;
  }
  node->children.push_back(c_node);
  return node;
}
Node* Parser::variable_declaration() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    if (tokenizer.get_last_token().op == "var") {
      Node* node = new Node(VARIABLE_DECLARATION);
      node->token = tokenizer.get_last_token();
      node->children.push_back(identifier());
      if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
        node->children.push_back(expression());
      }
      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return nullptr;
}

}  // namespace Parser
