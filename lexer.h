#ifndef LEXER_H
#define LEXER_H

#define MAX_LEXEMA 256
#define HASH_SIZE 211

typedef enum {
    TOK_ID,
    TOK_PROGRAM, TOK_VAR, TOK_INTEGER, TOK_REAL, TOK_BEGIN, TOK_END,
    TOK_IF, TOK_THEN, TOK_ELSE, TOK_WHILE, TOK_DO,
    TOK_NUM_INT, TOK_NUM_REAL,
    OP_EQ, OP_GE, OP_MUL, OP_NE, OP_LE, OP_DIV, OP_GT, OP_AD, OP_ASS, OP_LT, OP_MIN,
    SMB_OBC, SMB_COM, SMB_CBC, SMB_SEM, SMB_OPA, SMB_CPA, TOK_DOT,
    TOK_UNKNOWN, TOK_EOF
} TokenType;

typedef struct {
    TokenType type;
    char lexema[MAX_LEXEMA];
    int linha;
    int coluna;
} Token;

typedef struct Sym {
    char *nome;
    char *lexema;
    struct Sym *next;
} Sym;

#endif
