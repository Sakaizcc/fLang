#include <parser/ast.h>
#include <parser/parser.cpp>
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

int main(){
    AST *a = createnode(Nodetype::IDENTIFIER,"a" ,NULL,NULL);
    AST *b = createnode(Nodetype::IDENTIFIER, "20" , NULL ,NULL);
    AST *bin = createnode(Nodetype::OP , "*" ,a ,b);

}