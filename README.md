# Spec

File extension: `.whdg`

## CFG so far:

S -> P $  
P -> Stmt*  
Expr -> INT_LITERAL | FLOAT_LITERAL  
Stmt -> ("print" | "println") Expr ";"

...more later