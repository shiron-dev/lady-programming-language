#include "executor.h"

#include <cmath>

#include "../lady/builtin/builtin_func.h"

#define BOOL_TRUE_LITERAL_OP "true"

namespace Executor {

Executor::Executor() {}
Executor::~Executor() {}
void Executor::run_ast(Parser::Node* ast_node) {
  if (ast_node->type != Parser::TRANSLATION_UNIT ||
      ast_node->children.size() == 0) {
    throw;
  }
  LadyObject* obj = node_runner(ast_node->children[0]);
  delete obj;
}
LadyObject* Executor::node_runner(Parser::Node* node) {
  Parser::NodeType type = node->type;
  if (type == Parser::CONSTANT_EXPRESSION ||
      type == Parser::ADDITIVE_EXPRESSION ||
      type == Parser::MULTIPLICATIVE_EXPRESSION) {
    if (node->is_lr) {
      return run_expr(node);
    }
  }
  if (type == Parser::EQUALITY_EXPRESSION ||
      type == Parser::RELATIONAL_EXPRESSION) {
    if (node->is_lr) {
      return run_logical_expr(node);
    }
  }
  if (type == Parser::PRIMARY_EXPRESSION) {
    return primary_node_to_obj(node);
  }
  if (type == Parser::DIRECT_DECLARATOR) {
    return run_func(node);
  }
  if (type == Parser::PARAMETER_TYPE_LIST) {
    LadyObject* ret = new LadyObject(Lady::LADY_VALUE);
    ret->get_value()->set_type(Lady::LADY_OBJ);
    for (Parser::Node* n : node->children) {
      ret->get_value()->children.push_back(node_runner(n));
    }
    return ret;
  }
  if (type == Parser::PARAMETER_DECLARATION) {
    return node_runner(node->children[0]);
  }
  if (type == Parser::SCOPE_UNIT) {
    return run_scope(node);
  }
  if (type == Parser::DECLARATION) {
    return declaration(node);
  }
  if (type == Parser::ASSIGNMENT_EXPRESSION) {
    return assign_var(node);
  }
  if (type == Parser::VARIABLE_IDENTIFIER) {
    return get_var(node);
  }
  if (type == Parser::EXPRESSION_STATEMENT) {
    return node_runner(node->children[0]);
  }
  if (type == Parser::SELECTION_STATEMENT) {
    LadyObject* obj = node_runner(node->children[0]);
    if (obj->get_value()->get_type() != Lady::LADY_BOOL) {
      throw;
    }
    bool flag = obj->get_value()->get_bool();
    delete obj;
    if (flag) {
      if (node->children.size() >= 2) {
        return node_runner(node->children[1]);
      }
    } else {
      if (node->children.size() >= 3) {
        return node_runner(node->children[2]);
      }
    }

    return new LadyObject(Lady::LADY_NONE);
  }
  if (type == Parser::ITERATION_STATEMENT) {
    LadyObject* last_obj = new LadyObject(Lady::LADY_NONE);
    if (node->token.op == "for") {
      if (node->children.size() < 3) {
        return last_obj;
      }
      LadyObject* target_obj = node_runner(node->children[1]);
      for (LadyObject* i_obj : target_obj->get_value()->children) {
        scope_obj_stack.push_back(Lady::ScopeObj());
        scope_obj_stack.back().local_obj_list[node->children[0]->token.op] =
            i_obj;
        last_obj = run_scope(node->children[2], false);
      }
    } else {
      if (node->children.size() < 2) {
        return last_obj;
      }
      while (true) {
        LadyObject* obj = node_runner(node->children[0]);
        if (obj->get_value()->get_type() != Lady::LADY_BOOL) {
          throw;
        }
        bool flag = obj->get_value()->get_bool();
        delete obj;
        if (!flag) {
          break;
        }
        delete last_obj;
        last_obj = node_runner(node->children[1]);
      }

      return last_obj;
    }
  }
  if (type == Parser::JUMP_STATEMENT) {
    is_jump_stack.top() = true;
    if (node->token.op == "return") {
      return node_runner(node->children[0]);
    }
  }
  if (type == Parser::SECTION_EXPRESSION) {
    return run_section_expr(node);
  }
  if (type == Parser::FUNCTION_DEFINITION) {
    return func_def(node);
  }

  return nullptr;
}
LadyObject* Executor::run_scope(Parser::Node* node, bool is_scope_create,
                                bool is_scope_delete) {
  if (node->children.size() < 1) {
    throw;
  }
  if (is_scope_create) {
    scope_obj_stack.push_back(Lady::ScopeObj());
  }
  LadyObject* last_obj = new LadyObject(Lady::LADY_NONE);
  for (Parser::Node* c_node : node->children) {
    delete last_obj;
    last_obj = node_runner(c_node);
    if (!is_jump_stack.empty() && is_jump_stack.top()) {
      break;
    }
  }

  if (is_scope_delete) {
    delete_top_scope_obj();
  }
  return last_obj;
}
LadyObject* Executor::run_expr(Parser::Node* node) {
  LadyObject* ret = new LadyObject(Lady::LADY_VALUE);
  ret->get_value()->set_type(Lady::LADY_NUM);
  LadyObject* l_value = node_runner(node->children[0]);
  LadyObject* r_value = node_runner(node->children[1]);
  switch (node->token.type) {
    case Tokenizer::ADD_OP_TOKEN:
      ret->get_value()->set_num(l_value->get_value()->get_num() +
                                r_value->get_value()->get_num());
      break;
    case Tokenizer::SUB_OP_TOKEN:
      ret->get_value()->set_num(l_value->get_value()->get_num() -
                                r_value->get_value()->get_num());
      break;
    case Tokenizer::MUL_OP_TOKEN:
      ret->get_value()->set_num(l_value->get_value()->get_num() *
                                r_value->get_value()->get_num());
      break;
    case Tokenizer::DIV_OP_TOKEN:
      ret->get_value()->set_num(l_value->get_value()->get_num() /
                                r_value->get_value()->get_num());
    case Tokenizer::MOD_OP_TOKEN:
      ret->get_value()->set_num(fmod(l_value->get_value()->get_num(),
                                     r_value->get_value()->get_num()));
      break;
    default:
      throw;
      break;
  }
  delete l_value;
  delete r_value;
  return ret;
}
LadyObject* Executor::run_logical_expr(Parser::Node* node) {
  LadyObject* ret = new LadyObject(Lady::LADY_VALUE);
  ret->get_value()->set_type(Lady::LADY_BOOL);
  LadyObject* l_value = node_runner(node->children[0]);
  LadyObject* r_value = node_runner(node->children[1]);
  switch (node->type) {
    case Parser::EQUALITY_EXPRESSION:
      if (node->token.op == "==") {
        ret->get_value()->set_bool(l_value->get_value()->get_to_str() ==
                                   r_value->get_value()->get_to_str());
      } else if (node->token.op == "!=") {
        ret->get_value()->set_bool(l_value->get_value()->get_to_str() !=
                                   r_value->get_value()->get_to_str());
      } else {
        throw;
      }
      break;
    case Parser::RELATIONAL_EXPRESSION:
      if (node->token.op == "<") {
        ret->get_value()->set_bool(l_value->get_value()->get_num() <
                                   r_value->get_value()->get_num());
      } else if (node->token.op == "<=") {
        ret->get_value()->set_bool(l_value->get_value()->get_num() <=
                                   r_value->get_value()->get_num());
      } else if (node->token.op == ">") {
        ret->get_value()->set_bool(l_value->get_value()->get_num() >
                                   r_value->get_value()->get_num());
      } else if (node->token.op == ">=") {
        ret->get_value()->set_bool(l_value->get_value()->get_num() >=
                                   r_value->get_value()->get_num());
      } else {
        throw;
      }
      break;
    default:
      throw;
      break;
  }
  return ret;
}
LadyObject* Executor::run_section_expr(Parser::Node* node) {
  if (node->type == Parser::SECTION_EXPRESSION && node->token.op == "...") {
    LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
    LadyObject* l_value = node_runner(node->children[0]);
    LadyObject* r_value = node_runner(node->children[1]);
    if (l_value->get_value()->get_type() != Lady::LADY_NUM ||
        r_value->get_value()->get_type() != Lady::LADY_NUM) {
      throw;
    }
    obj->get_value()->set_type("List<num>");
    double n = r_value->get_value()->get_num();
    for (double i = l_value->get_value()->get_num(); i <= n; i++) {
      LadyObject* num_obj = new LadyObject(Lady::LADY_VALUE);
      num_obj->get_value()->set_type(Lady::LADY_NUM);
      num_obj->get_value()->set_num(i);
      obj->get_value()->children.push_back(num_obj);
    }

    return obj;
  }
  throw;
}

LadyObject* Executor::run_func(Parser::Node* node) {
  LadyObject* args = nullptr;
  if (node->children.size() != 0) {
    args = node_runner(node->children[0]);
  }
  is_jump_stack.push(false);
  Lady::BuiltIn::BuiltInFuncType builtin_type =
      Lady::BuiltIn::get_builtin_func_type_by_name(node->token.op);
  LadyObject* ret = new LadyObject(Lady::LADY_NONE);
  if (builtin_type != Lady::BuiltIn::NONE) {
    Lady::LadyFuncObject* func =
        Lady::BuiltIn::get_lady_builtin_func(builtin_type);
    ret = func->run_func(args);
    delete func;
  } else {
    LadyObject* func_obj = new LadyObject(*get_variable(node->token.op));
    size_t last_scope_size = scope_obj_stack.size();
    scope_obj_stack.push_back(Lady::ScopeObj());
    if (args != nullptr) {
      for (size_t i = 0; i < args->get_value()->children.size(); i++) {
        scope_obj_stack.back()
            .local_obj_list[func_obj->get_func()->arg_list[i]] =
            new LadyObject(*args->get_value()->children[i]);
      }
    }

    ret = run_scope(func_obj->get_func()->get_ast_node(), false);

    if (func_obj != nullptr) {
      delete func_obj;
    }
    while (last_scope_size < scope_obj_stack.size()) {
      delete_top_scope_obj();
    }
  }

  is_jump_stack.pop();

  if (args != nullptr) {
    delete args;
  }
  if (ret == nullptr) {
    // std::cout << "Function running error." << std::endl;
  }

  return ret;
}

LadyObject* Executor::primary_node_to_obj(Parser::Node* node) {
  if (node->children[0]->type == Parser::NUMBER_LITERAL) {
    LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
    obj->get_value()->set_type(Lady::LADY_NUM);
    obj->get_value()->set_num(std::stod(node->children[0]->token.op));
    return obj;
  } else if (node->children[0]->type == Parser::STRING_LITERAL) {
    LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
    obj->get_value()->set_type(Lady::LADY_STRING);
    obj->get_value()->set_str(node->children[0]->token.op);
    return obj;
  } else if (node->children[0]->type == Parser::BOOL_LITERAL) {
    LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
    obj->get_value()->set_type(Lady::LADY_BOOL);
    obj->get_value()->set_bool(node->children[0]->token.op ==
                               BOOL_TRUE_LITERAL_OP);
    return obj;
  } else {
    return node_runner(node->children[0]);
  }
}

LadyObject* Executor::declaration(Parser::Node* node) {
  std::string var_name = "";
  if (node->children[0]->type == Parser::ASSIGNMENT_EXPRESSION) {
    var_name = node->children[0]->children[0]->token.op;
  } else {
    var_name = node->children[0]->token.op;
  }
  if (is_value_in_scope(scope_obj_stack.back(), var_name)) {
    throw;
  }
  LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
  scope_obj_stack.back().local_obj_list[var_name] = obj;
  if (node->children[0]->type == Parser::ASSIGNMENT_EXPRESSION) {
    LadyObject* ret = assign_var(node->children[0]);
    return ret;
  } else {
    return new LadyObject(*obj);
  }
}

LadyObject* Executor::assign_var(Parser::Node* node) {
  if (node->children[0]->type != Parser::VARIABLE_IDENTIFIER) {
    throw;
  }

  std::string var_name = node->children[0]->token.op;

  LadyObject* variable = get_variable(var_name);

  LadyObject* obj = node_runner(node->children[1]);

  delete variable;
  set_variable(var_name, obj);

  return new LadyObject(*obj);
}
LadyObject* Executor::get_var(Parser::Node* node) {
  return new LadyObject(*get_variable(node->token.op));
}
LadyObject* Executor::get_variable(std::string var_name) {
  for (size_t i = scope_obj_stack.size() - 1; 0 <= i; i--) {
    if (is_value_in_scope(scope_obj_stack[i], var_name)) {
      LadyObject* obj = scope_obj_stack[i].local_obj_list[var_name];
      return obj;
    }
  }
  throw;
}
void Executor::set_variable(std::string var_name, LadyObject* obj) {
  for (size_t i = scope_obj_stack.size() - 1; 0 <= i; i--) {
    if (is_value_in_scope(scope_obj_stack[i], var_name)) {
      scope_obj_stack[i].local_obj_list[var_name] = obj;
      return;
    }
  }
  throw;
}
void Executor::delete_top_scope_obj() {
  Lady::ScopeObj scope = scope_obj_stack.back();
  for (std::pair<std::string, LadyObject*> obj : scope.local_obj_list) {
    delete obj.second;
  }
  scope_obj_stack.pop_back();
}

LadyObject* Executor::func_def(Parser::Node* node) {
  if (node->type != Parser::FUNCTION_DEFINITION) {
    throw;
  }

  std::string func_name = node->token.op;

  if (is_value_in_scope(scope_obj_stack.back(), func_name)) {
    throw;
  }

  LadyObject* func = new LadyObject(Lady::LADY_FUNC);
  for (Parser::Node* c_node : node->children[0]->children) {
    func->get_func()->arg_list.push_back(
        c_node->children[0]->children[0]->token.op);
  }
  func->get_func()->set_ast_node(node->children[1]);
  scope_obj_stack.back().local_obj_list[func_name] = func;
  return new LadyObject(Lady::LADY_NONE);
}

bool is_value_in_scope(const Lady::ScopeObj& scope, std::string var_name) {
  return scope.local_obj_list.count(var_name) != 0;
}
}  // namespace Executor
