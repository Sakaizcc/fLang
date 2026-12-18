#include <ast.h>
#include <parser.cpp>
#include <cstdlib>
#include <cstring>

AST* createnode(Nodetype type, const char* value, AST* left, AST* right) {
    AST* node = (AST*)malloc(sizeof(AST));

    node->type = type;
    node->val = strdup(value);
    node->left = left;
    node->right = right;
    return node;
}
