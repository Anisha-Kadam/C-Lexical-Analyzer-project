#include "lexer.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Stores opening bracket information
typedef struct
{
    char bracket;
    int line;
    int column;
} Bracket;

// Bracket matching stack
static Bracket stack[1000];
static int top = -1;

// Tracks source file position
static FILE *sourceFile = NULL;
static int currentChar;
static int currentLine = 1;
static int currentColumn = 1;

// List of C keywords
const char *keywords[32] = {"auto", "break", "extern", "int", "float", "char", "double",
                            "if", "else", "while", "for", "switch", "sizeof", "return",
                            "continue", "long", "short", "unsigned", "signed", "const",
                            "register", "static", "struct", "typedef", "union", "enum",
                            "default", "void", "volatile", "case", "do", "goto"};

// Initializes the lexer
void initLexer(FILE *fp)
{
    sourceFile = fp;

    currentLine = 1;
    currentColumn = 1;

    currentChar = fgetc(sourceFile);
}

// Reads and displays tokens
void processTokens(FILE *txt)
{
    Token token;

    top = -1;

    // Print token table header
    printf("\n");
    printf("╔═══════╦═══════╦═════════════════════════════════════╦════════════════════════╗\n");
    printf("║ %-5s ║ %-5s ║ %-35s ║ %-22s ║\n",
           "Line", "Col", "Lexeme", "Type");
    printf("╠═══════╬═══════╬═════════════════════════════════════╬════════════════════════╣\n");

    fprintf(txt, "\n");
    fprintf(txt, "╔═══════╦═══════╦═════════════════════════════════════╦════════════════════════╗\n");
    fprintf(txt, "║ %-5s ║ %-5s ║ %-35s ║ %-22s ║\n",
            "Line", "Col", "Lexeme", "Type");
    fprintf(txt, "╠═══════╬═══════╬═════════════════════════════════════╬════════════════════════╣\n");

    // Fetch tokens until EOF
    while (1)
    {
        token = getNextToken();
        const char *tokenName;

        if (token.type == TOKEN_EOF)
            break;

        // Check bracket matching
        checkBrackets(token);

        // Get token category name
        if (token.type == TOKEN_OPERATOR)
            tokenName = getOperatorName(token.lexeme);
        else
            tokenName = getTokenName(token.type);

        // Display colored token output
        printf("║ %-5d ║ %-5d ║ %s%-35s\033[0m ║ %s%-22s\033[0m ║\n",
               token.line_number,
               token.column_number,
               getColor(token.type),
               token.lexeme,
               getColor(token.type),
               tokenName);

        // Write token details to text file
        fprintf(txt, "║ %-5d ║ %-5d ║ %-35s ║ %-22s ║\n",
                token.line_number,
                token.column_number,
                token.lexeme,
                tokenName);
    }

    // Report unmatched opening brackets
    while (top != -1)
    {
        char missing;

        if (stack[top].bracket == '{')
            missing = '}';

        else if (stack[top].bracket == '(')
            missing = ')';

        else
            missing = ']';

        printf("║ %-5d ║ %-5d ║ \033[1;31m%-35c\033[0m ║ \033[1;31m%-22s\033[0m ║\n",
               stack[top].line,
               stack[top].column,
               missing,
               "MISSING CLOSE BRACKET");

        fprintf(txt, "║ %-5d ║ %-5d ║ %-35c ║ %-22s ║\n",
                stack[top].line,
                stack[top].column,
                missing,
                "MISSING CLOSE BRACKET");

        top--;
    }

    // Print table footer
    printf("╚═══════╩═══════╩═════════════════════════════════════╩════════════════════════╝\n");

    fprintf(txt, "╚═══════╩═══════╩═════════════════════════════════════╩════════════════════════╝\n");
}

// Returns the token category name
const char *getTokenName(TokenType type)
{
    switch (type)
    {
    case TOKEN_KEYWORD:
        return "KEYWORD";

    case TOKEN_IDENTIFIER:
        return "IDENTIFIER";

    case TOKEN_OPERATOR:
        return "OPERATOR";

    case TOKEN_PREPROCESSOR:
        return "PREPROCESSOR";

    case TOKEN_SYMBOL:
        return "SYMBOL";

    case TOKEN_INT_CONSTANT:
        return "INTEGER CONSTANT";

    case TOKEN_FLOAT_CONSTANT:
        return "FLOAT CONSTANT";

    case TOKEN_STRING_LITERAL:
        return "STRING LITERAL";

    case TOKEN_CHAR_CONSTANT:
        return "CHAR CONSTANT";

    case TOKEN_ERROR:
        return "ERROR";

    case TOKEN_EOF:
        return "EOF";

    case TOKEN_OPEN_BRACKET:
        return "OPEN BRACKET";

    case TOKEN_CLOSE_BRACKET:
        return "CLOSE BRACKET";

    case TOKEN_SEPARATOR:
        return "SEPARATOR";

    case TOKEN_TERMINATOR:
        return "TERMINATOR";

    case TOKEN_MEMBER_ACCESS:
        return "MEMBER ACCESS";

    default:
        return "UNKNOWN";
    }
}

// Returns terminal color for each token type
const char *getColor(TokenType type)
{
    switch (type)
    {
    case TOKEN_KEYWORD:
        return "\033[34m"; // Blue

    case TOKEN_IDENTIFIER:
        return "\033[32m"; // Green

    case TOKEN_OPERATOR:
        return "\033[33m"; // Yellow

    case TOKEN_PREPROCESSOR:
        return "\033[35m"; // Magenta

    case TOKEN_OPEN_BRACKET:
        return "\033[36m"; // Cyan

    case TOKEN_CLOSE_BRACKET:
        return "\033[31m"; // Red

    case TOKEN_SEPARATOR:
        return "\033[37m"; // White

    case TOKEN_TERMINATOR:
        return "\033[91m"; // Light Red

    case TOKEN_MEMBER_ACCESS:
        return "\033[96m"; // Light Cyan

    case TOKEN_INT_CONSTANT:
    case TOKEN_FLOAT_CONSTANT:
        return "\033[36m"; // Cyan

    case TOKEN_STRING_LITERAL:
    case TOKEN_CHAR_CONSTANT:
        return "\033[95m"; // Light Magenta

    case TOKEN_ERROR:
        return "\033[31m"; // Red

    default:
        return "\033[0m"; // Reset
    }
}

// Creates and initializes a token
Token makeToken(TokenType type, const char *lexeme,
                int line, int column)
{
    Token t = {0};

    t.type = type;

    snprintf(t.lexeme, sizeof(t.lexeme), "%s", lexeme);

    t.line_number = line;
    t.column_number = column;

    return t;
}

// Reads the next character and updates position
void advanceChar()
{
    if (currentChar == '\n')
    {
        currentLine++;
        currentColumn = 1;
    }
    else
    {
        currentColumn++;
    }

    currentChar = fgetc(sourceFile);
}

// Checks whether a word is a C keyword
int isKeyword(const char *word)
{
    int count = sizeof(keywords) / sizeof(keywords[0]);

    for (int i = 0; i < count; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

// Identifies and returns the next token
Token getNextToken(void)
{
    int idx = 0;
    char buffer[MAX_LEXEME_LEN];

// Appends characters to the token buffer
#define APPEND_CHAR(c)                 \
    do                                 \
    {                                  \
        if (idx < MAX_LEXEME_LEN - 1)  \
            buffer[idx++] = (char)(c); \
    } while (0)

    // Skip whitespace
    while (currentChar != EOF &&
           isspace((unsigned char)currentChar))
    {
        advanceChar();
    }

    // Check end of file
    if (currentChar == EOF)
    {
        return makeToken(TOKEN_EOF, "EOF",
                         currentLine, currentColumn);
    }

    int tokenStartLine = currentLine;
    int tokenStartColumn = currentColumn;

    // Identify preprocessor directives
    if (currentChar == '#')
    {
        int i = 0;

        int tokenStartLine = currentLine;
        int tokenStartColumn = currentColumn;

        while (currentChar != '\n' &&
               currentChar != '\r' &&
               currentChar != EOF)
        {
            if (i < MAX_LEXEME_LEN - 1)
            {
                buffer[i++] = currentChar;
            }

            advanceChar();
        }

        buffer[i] = '\0';

        return makeToken(TOKEN_PREPROCESSOR, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify comments and division operator
    if (currentChar == '/')
    {
        advanceChar();

        // Skip single-line comments
        if (currentChar == '/')
        {
            while (currentChar != '\n' && currentChar != EOF)
            {
                advanceChar();
            }

            return getNextToken();
        }

        // Skip multi-line comments
        else if (currentChar == '*')
        {
            advanceChar();

            while (currentChar != EOF)
            {
                if (currentChar == '*')
                {
                    advanceChar();

                    if (currentChar == '/')
                    {
                        advanceChar();
                        break;
                    }
                }
                else
                {
                    advanceChar();
                }
            }

            return getNextToken();
        }

        // Return division operator
        else
        {
            return makeToken(TOKEN_OPERATOR, "/",
                             tokenStartLine, tokenStartColumn);
        }
    }

    // Identify keywords and identifiers
    if (isalpha((unsigned char)currentChar) || currentChar == '_')
    {
        while (isalnum((unsigned char)currentChar) ||
               currentChar == '_')
        {
            APPEND_CHAR(currentChar);
            advanceChar();
        }

        buffer[idx] = '\0';

        if (isKeyword(buffer))
        {
            return makeToken(TOKEN_KEYWORD, buffer,
                             tokenStartLine, tokenStartColumn);
        }

        return makeToken(TOKEN_IDENTIFIER, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify integer and floating-point constants
    if (isdigit((unsigned char)currentChar))
    {
        int isFloat = 0;

        while (isdigit((unsigned char)currentChar))
        {
            APPEND_CHAR(currentChar);
            advanceChar();
        }

        if (currentChar == '.')
        {
            isFloat = 1;
            APPEND_CHAR(currentChar);
            advanceChar();

            while (isdigit((unsigned char)currentChar))
            {
                APPEND_CHAR(currentChar);
                advanceChar();
            }
        }

        buffer[idx] = '\0';

        return makeToken(
            isFloat ? TOKEN_FLOAT_CONSTANT : TOKEN_INT_CONSTANT,
            buffer, tokenStartLine, tokenStartColumn);
    }

    // Identify character constants
    if (currentChar == '\'')
    {
        APPEND_CHAR(currentChar);
        advanceChar();

        if (currentChar == '\\')
        {
            APPEND_CHAR(currentChar);
            advanceChar();
        }

        if (currentChar != EOF && currentChar != '\n' &&
            currentChar != '\'')
        {
            APPEND_CHAR(currentChar);
            advanceChar();
        }

        if (currentChar == '\'')
        {
            APPEND_CHAR(currentChar);
            advanceChar();

            buffer[idx] = '\0';

            return makeToken(TOKEN_CHAR_CONSTANT, buffer,
                             tokenStartLine, tokenStartColumn);
        }

        buffer[idx] = '\0';

        return makeToken(TOKEN_ERROR, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify string literals
    if (currentChar == '"')
    {
        APPEND_CHAR(currentChar);
        advanceChar();

        while (currentChar != '"' &&
               currentChar != EOF &&
               currentChar != '\n')
        {
            if (currentChar == '\\')
            {
                APPEND_CHAR(currentChar);
                advanceChar();

                if (currentChar == EOF || currentChar == '\n')
                    break;
            }

            APPEND_CHAR(currentChar);
            advanceChar();
        }

        if (currentChar == '"')
        {
            APPEND_CHAR(currentChar);
            advanceChar();

            buffer[idx] = '\0';

            return makeToken(TOKEN_STRING_LITERAL, buffer,
                             tokenStartLine, tokenStartColumn);
        }

        buffer[idx] = '\0';

        return makeToken(TOKEN_ERROR, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify opening brackets
    if (strchr("({[", currentChar) != NULL)
    {
        APPEND_CHAR(currentChar);
        buffer[idx] = '\0';

        advanceChar();

        return makeToken(TOKEN_OPEN_BRACKET, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify closing brackets
    if (strchr(")}]", currentChar) != NULL)
    {
        APPEND_CHAR(currentChar);
        buffer[idx] = '\0';

        advanceChar();

        return makeToken(TOKEN_CLOSE_BRACKET, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify separators
    if (currentChar == ',')
    {
        APPEND_CHAR(currentChar);
        buffer[idx] = '\0';

        advanceChar();

        return makeToken(TOKEN_SEPARATOR, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify statement terminators
    if (currentChar == ';')
    {
        APPEND_CHAR(currentChar);
        buffer[idx] = '\0';

        advanceChar();

        return makeToken(TOKEN_TERMINATOR, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify member access operator
    if (currentChar == '.')
    {
        APPEND_CHAR(currentChar);
        buffer[idx] = '\0';

        advanceChar();

        return makeToken(TOKEN_MEMBER_ACCESS, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Identify single and multi-character operators
    if (strchr("+-*%<>=!&|^~?:", currentChar) != NULL)
    {
        int firstChar = currentChar;

        APPEND_CHAR(currentChar);
        advanceChar();

        if ((firstChar == '+' && currentChar == '+') ||
            (firstChar == '-' && currentChar == '-') ||
            (firstChar == '=' && currentChar == '=') ||
            (firstChar == '!' && currentChar == '=') ||
            (firstChar == '&' && currentChar == '&') ||
            (firstChar == '|' && currentChar == '|') ||
            (firstChar == '<' && currentChar == '=') ||
            (firstChar == '>' && currentChar == '=') ||
            (firstChar == '+' && currentChar == '=') ||
            (firstChar == '-' && currentChar == '=') ||
            (firstChar == '*' && currentChar == '=') ||
            (firstChar == '%' && currentChar == '=') ||
            (firstChar == '<' && currentChar == '<') ||
            (firstChar == '>' && currentChar == '>'))
        {
            APPEND_CHAR(currentChar);
            advanceChar();
        }

        buffer[idx] = '\0';

        return makeToken(TOKEN_OPERATOR, buffer,
                         tokenStartLine, tokenStartColumn);
    }

    // Return error token for unknown characters
    APPEND_CHAR(currentChar);
    buffer[idx] = '\0';

    advanceChar();

    return makeToken(TOKEN_ERROR, buffer,
                     tokenStartLine, tokenStartColumn);
}

// Checks matching and mismatched brackets
void checkBrackets(Token token)
{
    char ch = token.lexeme[0];

    // Push opening brackets onto stack
    if (token.type == TOKEN_OPEN_BRACKET)
    {
        if (top < 999)
        {
            top++;

            stack[top].bracket = ch;
            stack[top].line = token.line_number;
            stack[top].column = token.column_number;
        }
    }

    // Match closing brackets with stack top
    else if (token.type == TOKEN_CLOSE_BRACKET)
    {
        if (top == -1)
        {
            printf("\nERROR: Unexpected closing bracket '%c' at line %d, column %d\n",
                   ch, token.line_number, token.column_number);
        }
        else if ((stack[top].bracket == '(' && ch == ')') ||
                 (stack[top].bracket == '{' && ch == '}') ||
                 (stack[top].bracket == '[' && ch == ']'))
        {
            top--;
        }

        else
        {
            printf("\nERROR: Mismatched closing bracket '%c' at line %d, column %d\n",
                   ch, token.line_number, token.column_number);

            top--;
        }
    }
}

// Returns the operator category
const char *getOperatorName(const char *op)
{
    // Identify assignment operators
    if (strcmp(op, "=") == 0 ||
        strcmp(op, "+=") == 0 ||
        strcmp(op, "-=") == 0 ||
        strcmp(op, "*=") == 0 ||
        strcmp(op, "/=") == 0 ||
        strcmp(op, "%=") == 0)
    {
        return "ASSIGNMENT OPERATOR";
    }

    // Identify arithmetic operators
    else if (strcmp(op, "+") == 0 ||
             strcmp(op, "-") == 0 ||
             strcmp(op, "*") == 0 ||
             strcmp(op, "/") == 0 ||
             strcmp(op, "%") == 0)
    {
        return "ARITHMETIC OPERATOR";
    }

    // Identify increment and decrement operators
    else if (strcmp(op, "++") == 0 ||
             strcmp(op, "--") == 0)
    {
        return "INC/DEC OPERATOR";
    }

    // Identify relational operators
    else if (strcmp(op, "<") == 0 ||
             strcmp(op, ">") == 0 ||
             strcmp(op, "<=") == 0 ||
             strcmp(op, ">=") == 0 ||
             strcmp(op, "==") == 0 ||
             strcmp(op, "!=") == 0)
    {
        return "RELATIONAL OPERATOR";
    }

    // Identify logical operators
    else if (strcmp(op, "&&") == 0 ||
             strcmp(op, "||") == 0 ||
             strcmp(op, "!") == 0)
    {
        return "LOGICAL OPERATOR";
    }

    // Identify bitwise operators
    else if (strcmp(op, "&") == 0 ||
             strcmp(op, "|") == 0 ||
             strcmp(op, "^") == 0 ||
             strcmp(op, "~") == 0 ||
             strcmp(op, "<<") == 0 ||
             strcmp(op, ">>") == 0)
    {
        return "BITWISE OPERATOR";
    }

    // Identify conditional operators
    else if (strcmp(op, "?") == 0 ||
             strcmp(op, ":") == 0)
    {
        return "CONDITIONAL OPERATOR";
    }

    return "UNKNOWN OPERATOR";
}