# Spec

File extension: `.whdg`

## CFG so far:

S -> P $  
P -> Stmt*  
Expr -> INT_LITERAL | FLOAT_LITERAL  
Stmt -> "print" "(" Expr ")" ";"  
Stmt -> "println" "(" Expr? ")" ";"

...more later