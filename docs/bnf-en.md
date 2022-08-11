```bnf
<translation-unit> ::= <scope-unit>

<scope-unit> ::= : {<statement>}*

<statement> ::= <expression-statement>
  | <selection-statement>
  | <iteration-statement>
  | <jump-statement>

<expression-statement> ::= <expression>
  | <external-declaration>

<expression> ::= <conditional-expression>
  | <assignment-expression>
  | <section-expression>

<assignment-expression> ::= <postfix-expression> <assignment-operator> <expression>

<assignment-operator> ::= =
  | *=
  | /=
  | %=
  | +=
  | -=

<section-expression> ::= <conditional-expression> ... <conditional-expression>

<conditional-expression> ::= <logical-or-expression>
  | <logical-or-expression> ? <expression> : <expression>

<logical-or-expression> ::= <logical-and-expression>
  | <logical-or-expression> || <logical-and-expression>

<logical-and-expression> ::= <equality-expression>
  | <logical-and-expression> && <equality-expression>

<equality-expression> ::= <relational-expression>
  | <equality-expression> == <relational-expression>
  | <equality-expression> != <relational-expression>

<relational-expression> ::= <additive-expression>
  | <relational-expression> < <additive-expression>
  | <relational-expression> <= <additive-expression>
  | <relational-expression> > <additive-expression>
  | <relational-expression> >= <additive-expression>

<additive-expression> ::= <multiplicative-expression>
  | <additive-expression> + <multiplicative-expression>
  | <additive-expression> - <multiplicative-expression>

<multiplicative-expression> ::= <postfix-expression>
  | <multiplicative-expression> * <postfix-expression>
  | <multiplicative-expression> / <postfix-expression>
  | <multiplicative-expression> % <postfix-expression>

<postfix-expression> ::= <call-expression>
  | <postfix-expression> ++
  | <postfix-expression> --

<call-expression> ::= <primary-expression>
  | <call-expression> [ <expression> ]
  | <call-expression> ( {<parameter-list>}? )
  | <call-expression> . <identifier>

<primary-expression> ::= <identifier>
  | <constant>
  | ( <expression> )

<constant> ::= <number-constant>
  | " <string-constant> "
//  | <enumeration-constant>

<parameter-list> ::= <parameter>
  | <parameter-list> , <parameter>

<parameter> ::= <expression>
  | <identifier> = <expression>

<external-declaration> ::= <function-definition>
  | <variable-declaration>

<function-definition> ::= fun <identifier> ( {<parameter-type-list>}? ) <scope-unit>

<parameter-type-list> ::= <parameter-type>
  | <parameter-type> , ...

<parameter-type> ::= <variable-declaration>

<variable-declaration> ::= var <identifier> {= <expression>}?

<selection-statement> ::= if ( <expression> ) <scope-unit>
  | if ( <expression> ) <scope-unit> else <scope-unit>

<iteration-statement> ::= while ( <expression> ) <scope-unit>
  | for ( <variable-declaration> in <call-expression> ) <scope-unit>

<jump-statement> ::= return <expression>
// | continue
// | break

```