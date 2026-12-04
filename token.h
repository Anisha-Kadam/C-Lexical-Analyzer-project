#ifndef TOKEN_H
#define TOKEN_H

#define MAX_LEXEME_LEN 256

typedef enum
{
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_OPERATOR,
    TOKEN_SYMBOL,
    TOKEN_INT_CONSTANT,
    TOKEN_FLOAT_CONSTANT,
    TOKEN_STRING_LITERAL,
    TOKEN_CHAR_CONSTANT,
    TOKEN_ERROR,
    TOKEN_EOF,
    TOKEN_PREPROCESSOR,
    TOKEN_OPEN_BRACKET,
    TOKEN_CLOSE_BRACKET,
    TOKEN_SEPARATOR,
    TOKEN_TERMINATOR,
    TOKEN_MEMBER_ACCESS,

} TokenType;

typedef struct
{
    TokenType type;
    char lexeme[MAX_LEXEME_LEN];
    int line_number;
    int column_number;

} Token;

enum STATUS
{
    success,
    failure
};

#endif