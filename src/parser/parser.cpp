#include "parser.h"

#include <cstring>
#include <iostream>
#include <utility>

#include "../common/utility.h"

#define BOOL_TRUE_LITERAL_OP "true"
#define BOOL_FALSE_LITERAL_OP "false"

namespace Parser {
void print_node(Node* current_node, int deep) {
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
  Node* node = new Node();
  node->type = TRANSLATION_UNIT;
  node->children.push_back(scope_unit());
  return node;
}
Node* Parser::scope_unit() {
  Node* root_node = new Node();

  while (tokenizer.consume(Tokenizer::NEW_LINE_TOKEN)) {
  }
  int top_indent = tokenizer.get_token_at_by_current(0).indent_no;
  root_node->type = SCOPE_UNIT;
  while (true) {
    while (tokenizer.consume(Tokenizer::NEW_LINE_TOKEN)) {
    }

    if (top_indent < tokenizer.get_token_at_by_current(0).indent_no) {
      root_node->children.push_back(scope_unit());
    }
    if (tokenizer.get_token_at_by_current(0).indent_no < top_indent) {
      break;
    }

    Node* node = statement();

    root_node->children.push_back(node);

    if (tokenizer.consume(Tokenizer::EOF_TOKEN)) {
      break;
    }
  }
  return root_node;
}

Node* Parser::statement() {
  Node* node = selection_statement();
  if (node != nullptr) {
    return node;
  }

  node = iteration_statement();
  if (node != nullptr) {
    return node;
  }

  node = jump_statement();
  if (node != nullptr) {
    return node;
  }

  node = new Node();
  node->type = EXPRESSION_STATEMENT;
  node->children.push_back(function_definition());
  return node;
}

Node* Parser::constant_expr() { return equality_expression(); }
Node* Parser::equality_expression() {
  Node* node = relational_expression();
  while (true) {
    if (node == nullptr) {
      return node;
    }
    if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN) ||
        tokenizer.consume(Tokenizer::EX_OP_TOKEN)) {
      if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
        Tokenizer::TokenObj token = tokenizer.get_token_at_by_current(-2);
        token.op += tokenizer.get_last_token().op;
        node = create_node_by_lr(EQUALITY_EXPRESSION, node,
                                 relational_expression());
        node->token = token;
        continue;
      } else {
        tokenizer.token_it_back();
      }
    }
    return node;
  }
}
Node* Parser::relational_expression() {
  Node* node = add_expr();
  while (true) {
    if (node == nullptr) {
      return node;
    }
    if (tokenizer.consume(Tokenizer::LT_OP_TOKEN) ||
        tokenizer.consume(Tokenizer::GT_OP_TOKEN)) {
      Tokenizer::TokenObj token = tokenizer.get_last_token();
      if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
        token.op += tokenizer.get_last_token().op;
      }
      node = create_node_by_lr(RELATIONAL_EXPRESSION, node, add_expr());
      node->token = token;
      continue;
    }
    return node;
  }
}
Node* Parser::add_expr() {
  Node* node = mul_expr();
  while (true) {
    if (node == nullptr) {
      return node;
    }
    if (tokenizer.consume(Tokenizer::ADD_OP_TOKEN) ||
        tokenizer.consume(Tokenizer::SUB_OP_TOKEN)) {
      Tokenizer::TokenObj token = tokenizer.get_last_token();
      node = create_node_by_lr(ADDITIVE_EXPRESSION, node, mul_expr());
      node->token = token;
    } else {
      return node;
    }
  }
}
Node* Parser::mul_expr() {
  Node* node = postfix_expr();
  while (true) {
    if (node == nullptr) {
      return node;
    }
    if (tokenizer.consume(Tokenizer::MUL_OP_TOKEN) ||
        tokenizer.consume(Tokenizer::DIV_OP_TOKEN) ||
        tokenizer.consume(Tokenizer::MOD_OP_TOKEN)) {
      Tokenizer::TokenObj token = tokenizer.get_last_token();
      node = create_node_by_lr(MULTIPLICATIVE_EXPRESSION, node, postfix_expr());
      node->token = token;
    } else {
      return node;
    }
  }
}
Node* Parser::postfix_expr() { return section_expression(); }
Node* Parser::primary_expr() {
  if (tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
    Node* node = new Node();
    node->type = PRIMARY_EXPRESSION;
    node->token = tokenizer.get_last_token();
    node->children.push_back(constant_expr());
    if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
      std::cout << "NO BRACKETS ERROR" << std::endl;
    }
    return node;
  }
  if (tokenizer.consume(Tokenizer::DOUBLE_QUOTE_OP_TOKEN)) {
    Node* node = new Node();
    node->type = PRIMARY_EXPRESSION;
    Node* str_node = new Node();
    node->children.push_back(str_node);
    str_node->type = STRING_LITERAL;
    str_node->token = tokenizer.get_last_token();
    str_node->token.op = "";
    while (tokenizer.while_token_before(Tokenizer::DOUBLE_QUOTE_OP_TOKEN)) {
      str_node->token.op += tokenizer.get_last_token(true).op;
    }
    tokenizer.consume(Tokenizer::DOUBLE_QUOTE_OP_TOKEN);
    return node;
  }
  Node* d_node = direct_declarator();
  if (d_node != nullptr) {
    return d_node;
  }
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    Node* node = new Node();
    node->type = PRIMARY_EXPRESSION;
    node->children.push_back(new Node());
    Tokenizer::TokenObj token = tokenizer.get_last_token();
    if (token.op == BOOL_TRUE_LITERAL_OP || token.op == BOOL_FALSE_LITERAL_OP) {
      node->children[0]->type = BOOL_LITERAL;
    } else if (utility::is_num(token.op)) {
      node->children[0]->type = NUMBER_LITERAL;
    } else {
      delete node;
      tokenizer.token_it_back();
      return assignment_expression();
    }
    node->children[0]->token = token;
    return node;
  }
  // コメント
  if (tokenizer.consume(Tokenizer::COMMENT_OP_TOKEN)) {
    Node* node = new Node();
    node->type = COMMENT;
    node->token = tokenizer.get_last_token();
    while (tokenizer.while_token_before(Tokenizer::NEW_LINE_TOKEN)) {
      node->token.op += tokenizer.get_last_token(true).op;
    }
    return node;
  }
  std::cout << "NO ANY TOKEN" << std::endl;
  throw;
}
Node* Parser::assignment_expression() {
  if (!tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    throw;
  }

  if (tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
    if (!tokenizer.consume(Tokenizer::EQ_OP_TOKEN)) {
      Node* var_node = new Node(VARIABLE_IDENTIFIER);
      var_node->token = tokenizer.get_token_at_by_current(-2);
      Tokenizer::TokenObj assign_token = tokenizer.get_last_token();
      Node* node = create_node_by_lr(ASSIGNMENT_EXPRESSION, var_node,
                                     function_definition());
      node->token = assign_token;
      return node;
    } else {
      tokenizer.token_it_back();
      tokenizer.token_it_back();
    }
  }
  Node* node = new Node(VARIABLE_IDENTIFIER);
  node->token = tokenizer.get_last_token();
  return node;
}
Node* Parser::direct_declarator() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    if (tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
      Node* node = new Node();
      node->token = tokenizer.get_token_at_by_current(-2);
      node->type = DIRECT_DECLARATOR;
      if (tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
        return node;
      }
      Node* param_node = param_type_list();
      node->children.push_back(param_node);
      if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
        std::cout << "NO BRACKETS ERROR AT DIRECT DECLARATOR" << std::endl;
      }
      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return nullptr;
}
Node* Parser::param_type_list() {
  Node* node = new Node();
  node->type = PARAMETER_TYPE_LIST;
  while (true) {
    Node* param = param_declaration();
    node->children.push_back(param);
    if (!tokenizer.consume(Tokenizer::COMMA_OP_TOKEN)) {
      return node;
    }
  }
}
Node* Parser::param_declaration() {
  Node* node = new Node();
  node->type = PARAMETER_DECLARATION;
  node->children.push_back(function_definition());
  return node;
}
Node* Parser::function_definition() {
  if (tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    if (tokenizer.get_last_token().op == "fun") {
      if (!tokenizer.consume(Tokenizer::ANY_TOKEN)) {
        throw;
      }
      Node* node = new Node();
      node->type = FUNCTION_DEFINITION;
      node->token = tokenizer.get_last_token();
      if (!tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
        throw;
      }
      Node* arg_node = new Node(PARAMETER_TYPE_LIST);
      node->children.push_back(arg_node);
      while (true) {
        Node* c_node = new Node(PARAMETER_DECLARATION);
        c_node->children.push_back(declaration());

        arg_node->children.push_back(c_node);

        if (!tokenizer.consume(Tokenizer::COMMA_OP_TOKEN)) {
          break;
        }
      }
      if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
        throw;
      }

      if (tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
        node->children.push_back(scope_unit());
        tokenizer.token_it_back();
      }

      return node;
    } else {
      tokenizer.token_it_back();
    }
  }
  return declaration();
}
Node* Parser::declaration() {
  if (tokenizer.consume(Tokenizer::VARIABLE_OP_TOKEN)) {
    Node* node = new Node(DECLARATION);
    node->token = tokenizer.get_last_token();
    node->children.push_back(assignment_expression());
    return node;
  }
  return constant_expr();
}

Node* Parser::section_expression() {
  Node* node = primary_expr();
  while (true) {
    if (node == nullptr) {
      return node;
    }
    if (tokenizer.consume(Tokenizer::SECTION_OP_TOKEN)) {
      Tokenizer::TokenObj token = tokenizer.get_last_token();
      node = create_node_by_lr(SECTION_EXPRESSION, node, primary_expr());
      node->token = token;
    } else {
      return node;
    }
  }
}

Node* Parser::selection_statement() {
  if (!tokenizer.consume(Tokenizer::IF_OP_TOKEN)) {
    return nullptr;
  }
  Node* node = new Node();
  node->type = SELECTION_STATEMENT;
  node->token = tokenizer.get_last_token();

  if (tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
    node->children.push_back(constant_expr());
    if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
      throw;
    }
  }
  if (tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
    node->children.push_back(scope_unit());
    tokenizer.token_it_back();
  }

  while (tokenizer.consume(Tokenizer::NEW_LINE_TOKEN)) {
  }

  if (tokenizer.consume(Tokenizer::ELSE_OP_TOKEN)) {
    if (!tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
      if (!tokenizer.consume(Tokenizer::IF_OP_TOKEN)) {
        throw;
      } else {
        tokenizer.token_it_back();
      }
    }
    node->children.push_back(scope_unit());
    tokenizer.token_it_back();
  }
  return node;
}
Node* Parser::iteration_statement() {
  bool for_flag = false;
  if (tokenizer.consume(Tokenizer::FOR_OP_TOKEN)) {
    for_flag = true;
  } else if (!tokenizer.consume(Tokenizer::WHILE_OP_TOKEN)) {
    return nullptr;
  }
  Node* node = new Node(ITERATION_STATEMENT);
  node->token = tokenizer.get_last_token();

  if (tokenizer.consume(Tokenizer::BRACKETS_L_OP_TOKEN)) {
    if (!for_flag) {
      node->children.push_back(constant_expr());
    } else {
      node->children.push_back(constant_expr());
      if (!tokenizer.consume(Tokenizer::ANY_TOKEN) ||
          tokenizer.get_last_token().op != "in") {
        throw;
      }
      node->children.push_back(constant_expr());
    }
    if (!tokenizer.consume(Tokenizer::BRACKETS_R_OP_TOKEN)) {
      throw;
    }
  }
  if (tokenizer.consume(Tokenizer::COLON_OP_TOKEN)) {
    node->children.push_back(scope_unit());
    tokenizer.token_it_back();
  }

  return node;
}
Node* Parser::jump_statement() {
  if (!tokenizer.consume(Tokenizer::ANY_TOKEN)) {
    return nullptr;
  }
  if (tokenizer.get_last_token().op != "return") {
    tokenizer.token_it_back();
    return nullptr;
  }

  Node* node = new Node(JUMP_STATEMENT);
  node->token = tokenizer.get_last_token();
  node->children.push_back(function_definition());
  return node;
}

}  // namespace Parser
