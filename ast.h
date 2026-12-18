#ifndef AST_H
#define AST_H
enum class Nodetype{
    NUM,
    IDENTIFIER,
    OP
};
struct AST{
    Nodetype type;
    char *val;

    AST *left;
    AST *right;
};
#endif