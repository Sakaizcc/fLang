/*
*Implementation of TOKENS
*Lexer
*Left Expressions: @ ~ ` $ ^ & | . , ;
*/
#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdio>
#include <cstdio>
#include <cstring>

bool writef(const char* filename, const char* content) {
    FILE* file = fopen(filename, "ab");

    if (!file) {
        return false;
    }

    size_t size = strlen(content);
    size_t written = fwrite(content, 1, size, file);

    fclose(file);

    return written == size;
}

enum class Token {
    IF, ELIF, ELSE, WHILE, FOR, RETURN,ADD,SUB,MUL,DIV,ADS,SDS,MDS,DDS,RBRACK,LBRACK,BACKS,
    INT, STRING, FLOAT, IMPORT, EXPORT, EQUAL,FUNC,GEQUAL,LEQUAL,MODULO,LBRACE,RBRACE,
    IDENTIFIER, NUMBER, UNKNOWN, END, ASG, NEQUAL,GREATER,LESSER,MODS,LPAREN,RPAREN
};

struct Lexeme {
    Token type;
    char *value;
};
Lexeme* tokens;
int count;
int pos = 0;
const char *tokenName(Token t) {
    switch (t) {
        case Token::BACKS: return "BACKSPACE";
        case Token::RBRACK: return "RBRACK";
        case Token::LBRACK: return "LBRACK";
        case Token::MODULO: return "MOD";
        case Token::MODS: return "MODEQ";
        case Token::ADD: return "ADD";
        case Token::SUB: return "SUB";
        case Token::DIV: return "DIV";
        case Token::MUL: return "MUL";
        case Token::MDS: return "MASSSIGN";
        case Token::SDS: return "SUBASSIGN";
        case Token::DDS: return "DIVASSIGN";
        case Token::ADS: return "ADASSIGN";
        case Token::LBRACE: return "LBRACE";
        case Token::RBRACE: return "RBRACE";
        case Token::LPAREN: return "LPAREN";
        case Token::RPAREN:return "RPAREN";
        case Token::IF: return "IF";
        case Token::FUNC: return "FUNC";
        case Token::ELIF: return "ELIF";
        case Token::ELSE: return "ELSE";
        case Token::WHILE: return "WHILE";
        case Token::FOR: return "FOR";
        case Token::RETURN: return "RETURN";
        case Token::INT: return "INT";
        case Token::STRING: return "STRING";
        case Token::FLOAT: return "FLOAT";
        case Token::IMPORT: return "IMPORT";
        case Token::EXPORT: return "EXPORT";
        case Token::IDENTIFIER: return "IDENTIFIER";
        case Token::NUMBER: return "NUMBER";
        case Token::UNKNOWN: return "UNKNOWN";
        case Token::ASG: return "ASSIGN";
        case Token::EQUAL: return "EQUALS";
        case Token::NEQUAL: return "NEQUAL";
        case Token::GREATER: return "GREATER";
        case Token::GEQUAL: return "GEQUAL";
        case Token::LEQUAL: return "LEQUAL";
        case Token::LESSER: return "LESSER";

        case Token::END: return "END";
    }
    return "INVALID";
}

char *grab(char *src, int from, int till) {
    if (from < 0 || till < from)
        return nullptr;

    char *rs = new char[till - from + 2];

    int j = 0;
    for (int i = from; i <= till; i++) {
        rs[j++] = src[i];
    }

    rs[j] = '\0';
    return rs;
}

Lexeme *lexer(char *src, int &count) {
    int len = strlen(src);
    Lexeme *tokens = new Lexeme[len + 1];

    count = 0;

    for (int i = 0; i < len;) {

        if (isspace((unsigned char)src[i])) {
            i++;
            continue;
        }

        int start = i;
        Token type = Token::UNKNOWN;
        if (src[i] == '+' && i + 1 < len && src[i + 1] == '=') {
            tokens[count++] = {
                Token::ADS,
                grab(src, i, i + 1)
            };

            i += 2;
            continue;
        }
        if (src[i] == '-' && i + 1 < len && src[i + 1] == '=') {
            tokens[count++] = {
                Token::SDS,
                grab(src, i, i + 1)
            };

            i += 2;
            continue;
        }
        if (src[i] == '*' && i + 1 < len && src[i + 1] == '=') {
            tokens[count++] = {
                Token::MDS,
                grab(src, i, i + 1)
            };

            i += 2;
            continue;
        }
        if (src[i] == '/' && i + 1 < len && src[i + 1] == '=') {
            tokens[count++] = {
                Token::DDS,
                grab(src, i, i + 1)
            };

            i += 2;
            continue;
        }
        if (src[i] == '!' && i + 1 < len && src[i + 1] == '=') {
            tokens[count++] = {
                Token::NEQUAL,
                grab(src, i, i + 1)
            };

            i += 2;
            continue;
        }
        if (src[i] == '%' && i + 1 < len && src[i + 1] == '=') {
            tokens[count++] = {
                Token::MODS,
                grab(src, i, i + 1)
            };

            i += 2;
            continue;
        }
        if(src[i] == '>' && i+1<len && src[i+1] == '='){
            tokens[count++] = {
                Token::GEQUAL,
                grab(src, i, i + 1)
            };

            i += 2;
            continue;
        }
        if(src[i] == '=' && i+1<len && src[i+1] == '<'){
            tokens[count++] = {
                Token::LEQUAL,
                grab(src, i, i + 1)
            };

            i += 2;
            continue;
        }
        if(src[i] == '%'){
            tokens[count++] = {
                Token::MODULO,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '('){
            tokens[count++] = {
                Token::LPAREN,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '\\'){
            tokens[count++] = {
                Token::BACKS,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '['){
            tokens[count++] = {
                Token::LBRACK,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == ']'){
            tokens[count++] = {
                Token::RBRACK,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == ')'){
            tokens[count++] = {
                Token::RPAREN,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '}'){
            tokens[count++] = {
                Token::LBRACE,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '{'){
            tokens[count++] = {
                Token::RBRACE,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '>'){
            tokens[count++] = {
                Token::GREATER,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '+'){
            tokens[count++] = {
                Token::ADD,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '-'){
            tokens[count++] = {
                Token::SUB,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '*'){
            tokens[count++] = {
                Token::MUL,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '/'){
            tokens[count++] = {
                Token::DIV,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if(src[i] == '<'){
            tokens[count++] = {
                Token::LESSER,
                grab(src,i,i)
            };
            i+=1;
            continue;
        }
        if (src[i] == '=') {
            if (i + 1 < len && src[i + 1] == '=') {
                tokens[count++] = {
                    Token::EQUAL,
                    grab(src, i, i + 1)
                };

                i += 2;
                continue;
            }

            tokens[count++] = {
                Token::ASG,
                grab(src, i, i)
            };

            i++;
            continue;
        }

        if (isalpha((unsigned char)src[i]) || src[i] == '_') {

            while (i < len &&
                (isalnum((unsigned char)src[i]) || src[i] == '_')) {
                i++;
            }

            char *temp = grab(src, start, i - 1);

            type = Token::IDENTIFIER;

            if (!strcmp(temp, "if")) type = Token::IF;
            else if (!strcmp(temp, "elif")) type = Token::ELIF;
            else if (!strcmp(temp, "else")) type = Token::ELSE;
            else if (!strcmp(temp, "while")) type = Token::WHILE;
            else if (!strcmp(temp, "for")) type = Token::FOR;
            else if (!strcmp(temp, "return")) type = Token::RETURN;
            else if (!strcmp(temp, "int")) type = Token::INT;
            else if (!strcmp(temp, "string")) type = Token::STRING;
            else if (!strcmp(temp, "float")) type = Token::FLOAT;
            else if (!strcmp(temp, "import")) type = Token::IMPORT;
            else if (!strcmp(temp, "export")) type = Token::EXPORT;
            else if (!strcmp(temp ,"fn"))type = Token::FUNC;
            tokens[count++] = {type, temp};
            continue;
        }

        if (isdigit((unsigned char)src[i])) {

            while (i < len && isdigit((unsigned char)src[i])) {
                i++;
            }

            tokens[count++] = {
                Token::NUMBER,
                grab(src, start, i - 1)
            };

            continue;
        }

        tokens[count++] = {
            Token::UNKNOWN,
            grab(src, i, i)
        };

        i++;
    }

    return tokens;
}