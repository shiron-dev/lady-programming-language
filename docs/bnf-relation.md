```mermaid
flowchart LR
translation-unit --> scope-unit
scope-unit --> statement

statement --> expression-statement
statement --> selection-statement
statement --> iteration-statement
statement --> jump-statement

expression-statement --> expression
expression-statement --> external-declaration
expression --> assignment-expression
expression --> section-expression
expression --> conditional-expression
expression --> logical-or-expression
expression --> logical-and-expression
expression --> equality-expression
expression --> relational-expression
expression --> additive-expression
expression --> multiplicative-expression
expression --> postfix-expression
expression --> call-expression
expression --> primary-expression
call-expression --> parameter-list
call-expression --> identifier
parameter-list --> parameter
primary-expression --> identifier
primary-expression --> constant
constant --> number-constant
constant --> string-constant

external-declaration --> function-definition
external-declaration --> variable-declaration
function-definition --> parameter-type-list
parameter-type-list --> parameter-type
parameter-type --> variable-declaration

```