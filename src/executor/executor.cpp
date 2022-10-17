#include "executor.h"

#include <cmath>

#include "../error.h"
#include "../lady/builtin/builtin_func.h"

#define BOOL_TRUE_LITERAL_OP "true"
#define EXECUTOR_ERROR return new LadyObject(Lady::LADY_NONE)

namespace Executor {

Executor::Executor() {
  scope_obj_stack.push_back(Lady::BuiltIn::get_builtin_func_scope());
}
Executor::~Executor() {}
LadyObject* Executor::run_ast(Node* ast_node) {
  return translation_unit(ast_node);
}
LadyObject* Executor::translation_unit(const Node* node) {
  if (node->children.size() == 1) {
    tracer.in_scope(
        ScopeTracer(node->token.code_place.file_name, node->token.code_place));
    return scope_unit(node->children[0]);
  } else {
    throw_error(
        Error("Translation unit has not tree", node->token.code_place, tracer));
    EXECUTOR_ERROR;
  }
}
LadyObject* Executor::scope_unit(const Node* node, bool is_create_scope,
                                 bool is_delete_scope) {
  LadyObject* lastObj = new LadyObject(Lady::LADY_NONE);
  if (is_create_scope) {
    scope_obj_stack.push_back(Lady::ScopeObj());
  }
  for (Node* c_node : node->children) {
    delete lastObj;
    lastObj = statement(c_node);
  }
  if (is_delete_scope) {
    scope_obj_stack.pop_back();
  }
  return lastObj;
}
LadyObject* Executor::statement(const Node* node) {
  if (node->children[0]->type == Parser::SELECTION_STATEMENT) {
    return selection_statement(node->children[0]);
  }
  if (node->children[0]->type == Parser::ITERATION_STATEMENT) {
    return iteration_statement(node->children[0]);
  }
  if (node->children[0]->type == Parser::JUMP_STATEMENT) {
    return jump_statement(node->children[0]);
  }
  if (node->children[0]->type == Parser::EXPRESSION_STATEMENT) {
    return expression_statement(node->children[0]);
  }
  throw_error(Error("Unknown statement", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::expression_statement(const Node* node) {
  if (node->children[0]->type == Parser::EXTERNAL_DECLARATION) {
    return external_declaration(node->children[0]);
  }
  if (node->children[0]->type == Parser::EXPRESSION) {
    return node_runner(node->children[0]);
  }

  throw_error(
      Error("Unknown expression statement ", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::selection_statement(const Node* node) {
  LadyObject* flag = node_runner(node->children[0]);
  LadyObject* last_obj;
  if (flag->get_value()->get_bool()) {
    last_obj = scope_unit(node->children[1]);
  } else {
    if (node->children.size() == 3) {
      if (node->children[2]->type == Parser::SCOPE_UNIT) {
        last_obj = scope_unit(node->children[2]);
      } else {
        last_obj = selection_statement(node->children[2]);
      }
    } else {
      last_obj = new LadyObject(Lady::LADY_NONE);
    }
  }
  delete flag;
  return last_obj;
}
LadyObject* Executor::iteration_statement(const Node* node) {
  LadyObject* last_obj = new LadyObject(Lady::LADY_NONE);
  if (node->token.op == "while") {
    while (node_runner(node->children[0])->get_value()->get_bool()) {
      delete last_obj;
      last_obj = scope_unit(node->children[1]);
    }
  } else if (node->token.op == "for") {
    LadyObject* list_obj = node_runner(node->children[1]);
    for (size_t i = 0; i < list_obj->get_value()->children.size(); i++) {
      Lady::ScopeObj scope;
      scope_obj_stack.push_back(scope);
      set_obj_in_scope_stack(node->children[0]->token.op,
                             list_obj->get_value()->children[i].second);
      delete last_obj;
      last_obj = scope_unit(node->children[2], false);
    }
  } else {
    delete last_obj;
    throw_error(Error("Unknown iteration " + node->token.op,
                      node->token.code_place, tracer));
    EXECUTOR_ERROR;
  }
  return last_obj;
}
LadyObject* Executor::jump_statement(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::node_runner(const Node* node) {
  if (node->type == Parser::EXPRESSION) {
    return node_runner(node->children[0]);
  }
  if (node->type == Parser::ASSIGNMENT_EXPRESSION) {
    return assignment_expression(node);
  }
  if (node->type == Parser::SECTION_EXPRESSION) {
    return section_expression(node);
  }
  if (node->type == Parser::CONDITIONAL_EXPRESSION) {
    return conditional_expression(node);
  }
  if (node->type == Parser::LOGICAL_OR_EXPRESSION) {
    return logical_or_expression(node);
  }
  if (node->type == Parser::LOGICAL_AND_EXPRESSION) {
    return logical_and_expression(node);
  }
  if (node->type == Parser::EQUALITY_EXPRESSION) {
    return equality_expression(node);
  }
  if (node->type == Parser::RELATIONAL_EXPRESSION) {
    return relational_expression(node);
  }
  if (node->type == Parser::ADDITIVE_EXPRESSION) {
    return additive_expression(node);
  }
  if (node->type == Parser::MULTIPLICATIVE_EXPRESSION) {
    return multiplicative_expression(node);
  }
  if (node->type == Parser::POSTFIX_EXPRESSION) {
    return postfix_expression(node);
  }
  if (node->type == Parser::CALL_EXPRESSION) {
    return call_expression(node);
  }
  if (node->type == Parser::PRIMARY_EXPRESSION) {
    return primary_expression(node);
  }
  if (node->type == Parser::VARIABLE_DECLARATION) {
    return variable_declaration(node);
  }
  if (node->type == Parser::IDENTIFIER) {
    return new LadyObject(*identifier(node));
  }

  throw_error(Error("Can not run node", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::external_declaration(const Node* node) {
  if (node->children[0]->type == Parser::FUNCTION_DEFINITION) {
    return function_definition(node->children[0]);
  }

  return node_runner(node->children[0]);
}
LadyObject* Executor::assignment_expression(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::section_expression(const Node* node) {
  LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
  LadyObject* l_obj = node_runner(node->children[0]);
  LadyObject* r_obj = node_runner(node->children[1]);
  obj->get_value()->set_type(Lady::LADY_LIST);
  int index = 0;
  for (double i = l_obj->get_value()->get_num();
       i <= r_obj->get_value()->get_num(); i++) {
    LadyObject* element_obj = new LadyObject(Lady::LADY_VALUE);
    element_obj->get_value()->set_type(Lady::LADY_NUM);
    element_obj->get_value()->set_num(i);
    obj->get_value()->children.push_back({std::to_string(index), element_obj});
  }
  return obj;
}
LadyObject* Executor::conditional_expression(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::logical_or_expression(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::logical_and_expression(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::equality_expression(const Node* node) {
  LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
  LadyObject* l_obj = node_runner(node->children[0]);
  LadyObject* r_obj = node_runner(node->children[1]);
  if (node->token.op == "==") {
    obj->get_value()->set_type(Lady::LADY_BOOL);
    obj->get_value()->set_bool(l_obj->get_value()->get_to_str() ==
                               r_obj->get_value()->get_to_str());
  } else if (node->token.op == "!=") {
    obj->get_value()->set_type(Lady::LADY_BOOL);
    obj->get_value()->set_bool(l_obj->get_value()->get_to_str() !=
                               r_obj->get_value()->get_to_str());
  } else {
    delete obj;
    delete l_obj;
    delete r_obj;
    throw_error(Error("Unknown equality " + node->token.op,
                      node->token.code_place, tracer));
    EXECUTOR_ERROR;
  }
  delete l_obj;
  delete r_obj;
  return obj;
}
LadyObject* Executor::relational_expression(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::additive_expression(const Node* node) {
  LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
  LadyObject* l_obj = node_runner(node->children[0]);
  LadyObject* r_obj = node_runner(node->children[1]);
  if (node->token.op == "+") {
    obj->get_value()->set_type(Lady::LADY_NUM);
    obj->get_value()->set_num(l_obj->get_value()->get_num() +
                              r_obj->get_value()->get_num());
  } else if (node->token.op == "-") {
    obj->get_value()->set_type(Lady::LADY_NUM);
    obj->get_value()->set_num(l_obj->get_value()->get_num() -
                              r_obj->get_value()->get_num());
  } else {
    delete obj;
    delete l_obj;
    delete r_obj;
    throw_error(Error("Unknown additive " + node->token.op,
                      node->token.code_place, tracer));
    EXECUTOR_ERROR;
  }
  delete l_obj;
  delete r_obj;
  return obj;
}
LadyObject* Executor::multiplicative_expression(const Node* node) {
  LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
  LadyObject* l_obj = node_runner(node->children[0]);
  LadyObject* r_obj = node_runner(node->children[1]);
  if (node->token.op == "*") {
    obj->get_value()->set_type(Lady::LADY_NUM);
    obj->get_value()->set_num(l_obj->get_value()->get_num() *
                              r_obj->get_value()->get_num());
  } else if (node->token.op == "/") {
    obj->get_value()->set_type(Lady::LADY_NUM);
    obj->get_value()->set_num(l_obj->get_value()->get_num() /
                              r_obj->get_value()->get_num());
  } else if (node->token.op == "%") {
    obj->get_value()->set_type(Lady::LADY_NUM);
    obj->get_value()->set_num(
        fmod(l_obj->get_value()->get_num(), r_obj->get_value()->get_num()));
  } else {
    delete obj;
    delete l_obj;
    delete r_obj;
    throw_error(Error("Unknown multiplicative " + node->token.op,
                      node->token.code_place, tracer));
    EXECUTOR_ERROR;
  }
  delete l_obj;
  delete r_obj;
  return obj;
}
LadyObject* Executor::postfix_expression(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::call_expression(const Node* node) {
  // トラッカー
  tracer.in_scope(
      ScopeTracer(node->children[0]->token.op, node->token.code_place));
  if (node->children[1]->type == Parser::PARAMETER_LIST) {
    LadyObject* args_obj = parameter_list(node->children[1]);
    const LadyObject* func_obj =
        get_obj_from_scope_stack(node->children[0]->token.op);
    if (func_obj->get_type() != Lady::LADY_FUNC) {
      throw_error(Error("Cannnot run " + node->children[0]->token.op,
                        node->token.code_place, tracer));
      EXECUTOR_ERROR;
    }
    LadyObject* ret = nullptr;
    if (func_obj->get_func()->is_builtin) {
      ret = func_obj->get_func()->run_func(args_obj);
    } else {
      // 引数
      Lady::ScopeObj scope = Lady::ScopeObj();
      int i = 0;
      for (auto obj : args_obj->get_value()->children) {
        if (obj.first == std::to_string(i)) {
          set_obj_in_scope_stack(func_obj->get_func()->arg_list[i], obj.second);
        } else {
          set_obj_in_scope_stack(obj.first, obj.second);
        }
        i++;
      }
      // 実行
      ret = scope_unit(func_obj->get_func()->get_ast_node(), false);
    }

    tracer.out_scope();

    delete args_obj;
    return ret;
  }
  throw_error(Error("Call error", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::primary_expression(const Node* node) {
  if (node->children[0]->type == Parser::CONSTANT) {
    return constant(node->children[0]);
  }
  if (node->children[0]->type == Parser::EXPRESSION) {
    return node_runner(node->children[0]);
  }

  throw_error(Error("Can not exec primary", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::parameter_list(const Node* node) {
  LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
  obj->get_value()->set_type(Lady::LADY_OBJ);
  int i = 0;
  for (Node* c_node : node->children) {
    std::string key = std::to_string(i);
    if (c_node->children[0]->type == Parser::IDENTIFIER) {
      key = c_node->children[0]->token.op;
    } else {
      i++;
    }
    obj->get_value()->children.push_back({key, parameter(c_node)});
  }
  return obj;
}
LadyObject* Executor::parameter(const Node* node) {
  if (node->children[0]->type == Parser::IDENTIFIER) {
    return node_runner(node->children[1]);
  }
  return node_runner(node->children[0]);
}
LadyObject* Executor::constant(const Node* node) {
  if (node->children[0]->type == Parser::NUMBER_CONSTANT) {
    return number_constant(node->children[0]);
  }
  if (node->children[0]->type == Parser::STRING_CONSTANT) {
    return string_constant(node->children[0]);
  }

  throw_error(Error("Can not exec constant", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::comment(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::number_constant(const Node* node) {
  LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
  obj->get_value()->set_type(Lady::LADY_NUM);
  obj->get_value()->set_num(std::stod(node->token.op));
  return obj;
}
LadyObject* Executor::string_constant(const Node* node) {
  LadyObject* obj = new LadyObject(Lady::LADY_VALUE);
  obj->get_value()->set_type(Lady::LADY_STRING);
  obj->get_value()->set_str(node->token.op);
  return obj;
}
LadyObject* Executor::function_definition(const Node* node) {
  LadyObject* func = new LadyObject(Lady::LADY_FUNC);
  // astセット
  func->get_func()->set_ast_node(node->children[2]);
  // 引数セット
  std::vector<std::string> arg_list;
  for (Node* c_node : node->children[1]->children) {
    // parameter-type -> variable-declaration -> identifier
    arg_list.push_back(c_node->children[0]->children[0]->token.op);
  }
  func->get_func()->arg_list = arg_list;

  set_obj_in_scope_stack(node->children[0]->token.op, func);

  return new LadyObject(*func);
}
LadyObject* Executor::parameter_type_list(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::parameter_type(const Node* node) {
  //
  throw_error(Error("Unimplemented", node->token.code_place, tracer));
  EXECUTOR_ERROR;
}
LadyObject* Executor::variable_declaration(const Node* node) {
  LadyObject* obj;
  if (node->children.size() == 2) {
    obj = node_runner(node->children[1]);
  } else {
    obj = new LadyObject(Lady::LADY_VALUE);
  }
  set_obj_in_scope_stack(node->children[0]->token.op, obj);
  return obj;
}
const LadyObject* Executor::identifier(const Node* node) {
  return get_obj_from_scope_stack(node->token.op);
}

const LadyObject* Executor::get_obj_from_scope_stack(std::string identifier) {
  for (size_t i = scope_obj_stack.size() - 1; 0 <= i; i--) {
    if (scope_obj_stack[i].local_obj_list.count(identifier) != 0) {
      return scope_obj_stack[i].local_obj_list[identifier];
    }
  }
  throw_error(Error("Unknown identifier " + identifier, tracer));
  EXECUTOR_ERROR;
}
void Executor::set_obj_in_scope_stack(std::string identifier, LadyObject* obj) {
  if (scope_obj_stack.back().local_obj_list.count(identifier) != 0) {
    delete scope_obj_stack.back().local_obj_list[identifier];
  }
  scope_obj_stack.back().local_obj_list[identifier] = new LadyObject(*obj);
}

}  // namespace Executor
