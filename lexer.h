#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include "token.h"

// Lexer functions
void initLexer(FILE *fp);
Token getNextToken();

// Token information
const char *getTokenName(TokenType type);
const char *getColor(TokenType type);


// Token processing
void processTokens(FILE *txt);
void checkBrackets(Token token);
const char *getOperatorName(const char *op);


#endif