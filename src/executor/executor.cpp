#include "executor.h"

#include <cmath>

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
    return scope_unit(node->children[0]);
  } else {
    EXECUTOR_ERROR;
  }
}
LadyObject* Executor::scope_unit(const Node* node) {
  LadyObject* lastObj = new LadyObject(Lady::LADY_NONE);
  for (Node* c_node : node->children) {
    delete lastObj;
    lastObj = statement(c_node);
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
  EXECUTOR_ERROR;
}
LadyObject* Executor::expression_statement(const Node* node) {
  if (node->children[0]->type == Parser::EXTERNAL_DECLARATION) {
    return external_declaration(node->children[0]);
  }
  if (node->children[0]->type == Parser::EXPRESSION) {
    return expression(node->children[0]);
  }
  EXECUTOR_ERROR;
}
LadyObject* Executor::selection_statement(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::iteration_statement(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::jump_statement(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::expression(const Node* node) {
  if (node->children[0]->type == Parser::ASSIGNMENT_EXPRESSION) {
    return assignment_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::SECTION_EXPRESSION) {
    return section_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::CONDITIONAL_EXPRESSION) {
    return conditional_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::LOGICAL_OR_EXPRESSION) {
    return logical_or_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::LOGICAL_AND_EXPRESSION) {
    return logical_and_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::EQUALITY_EXPRESSION) {
    return equality_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::RELATIONAL_EXPRESSION) {
    return relational_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::ADDITIVE_EXPRESSION) {
    return additive_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::MULTIPLICATIVE_EXPRESSION) {
    return multiplicative_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::POSTFIX_EXPRESSION) {
    return postfix_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::CALL_EXPRESSION) {
    return call_expression(node->children[0]);
  }
  if (node->children[0]->type == Parser::PRIMARY_EXPRESSION) {
    return primary_expression(node->children[0]);
  }
  EXECUTOR_ERROR;
}
LadyObject* Executor::external_declaration(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::assignment_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::section_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::conditional_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::logical_or_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::logical_and_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::equality_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::relational_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::additive_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::multiplicative_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::postfix_expression(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::call_expression(const Node* node) {
  if (node->children[1]->type == Parser::PARAMETER_LIST) {
    LadyObject* args_obj = parameter_list(node->children[1]);
    const LadyObject* func_obj =
        get_obj_from_scope_stack(node->children[0]->token.op);
    if (func_obj->get_type() != Lady::LADY_FUNC) {
      EXECUTOR_ERROR;
    }
    LadyObject* ret = func_obj->get_func()->run_func(args_obj);
    delete args_obj;
    return ret;
  }
  EXECUTOR_ERROR;
}
LadyObject* Executor::primary_expression(const Node* node) {
  if (node->children[0]->type == Parser::CONSTANT) {
    return constant(node->children[0]);
  }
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
    return expression(node->children[1]);
  }
  return expression(node->children[0]);
}
LadyObject* Executor::constant(const Node* node) {
  if (node->children[0]->type == Parser::NUMBER_CONSTANT) {
    return number_constant(node->children[0]);
  }
  if (node->children[0]->type == Parser::STRING_CONSTANT) {
    return string_constant(node->children[0]);
  }
  EXECUTOR_ERROR;
}
LadyObject* Executor::comment(const Node* node) {
  //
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
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::parameter_type_list(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::parameter_type(const Node* node) {
  //
  EXECUTOR_ERROR;
}
LadyObject* Executor::variable_declaration(const Node* node) {
  //
  EXECUTOR_ERROR;
}

const LadyObject* Executor::get_obj_from_scope_stack(std::string identifier) {
  for (size_t i = scope_obj_stack.size() - 1; 0 <= i; i--) {
    if (scope_obj_stack[i].local_obj_list.count(identifier) != 0) {
      return scope_obj_stack[i].local_obj_list[identifier];
    }
  }
  EXECUTOR_ERROR;
}

}  // namespace Executor
