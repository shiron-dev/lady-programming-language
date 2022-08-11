```mermaid
flowchart
translation_unit --> scope_unit
scope_unit --> scope_unit
scope_unit --> statement
statement --> selection_statement
selection_statement --> constant_expr
selection_statement --> scope_unit
statement --> iteration_statement
iteration_statement --> constant_expr
iteration_statement --> scope_unit
statement --> jump_statement
jump_statement --> function_definition
statement --> function_definition --> declaration --> constant_expr --> equality_expression --> relational_expression --> add_expr --> mul_expr --> postfix_expr --> section_expression --> primary_expr
function_definition --> param_type_list
function_definition --> scope_unit
declaration --> assignment_expression --> function_definition
primary_expr --> constant_expr
primary_expr --> direct_declarator
primary_expr --> assignment_expression
direct_declarator --> param_type_list
param_type_list --> param_declaration --> function_definition
function_definition --> param_type_list
function_definition --> scope_unit
function_definition --> declaration
declaration --> assignment_expression
declaration --> constant_expr
```
