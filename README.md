# C Lexical Analyzer

## Overview

A **Lexical Analyzer implemented in C** that reads a source code file and converts it into a sequence of tokens. It scans the input character by character, identifies lexemes, and classifies them into their respective token categories.

The analyzer displays the line number, column number, lexeme, and token type in a structured tabular format.

## Features

- Reads C source code from an input file.
- Identifies and classifies different types of tokens.
- Tracks the line number and column number of each lexeme.
- Recognizes keywords, identifiers, constants, operators, and special symbols.
- Handles preprocessor directives.
- Recognizes string literals.
- Handles single-line and multi-line comments.
- Displays token information in a formatted table.
- Stores the lexical analysis output in `text.txt`.
- Accepts input filenames through command-line arguments.

## Token Categories

The lexical analyzer identifies the following token categories:

| Token Category | Examples |
|---|---|
| Preprocessor | `#include <stdio.h>` |
| Keywords | `int`, `if`, `else`, `return` |
| Identifiers | `main`, `sum`, `x`, `y` |
| Integer Constants | `10`, `15`, `5` |
| Floating Constants | `5.5`, `3.14` |
| Character Constants | `'A'`, `'B'` |
| String Literals | `"Hello World"` |
| Arithmetic Operators | `+`, `-`, `*`, `/` |
| Relational Operators | `>`, `<`, `==`, `!=` |
| Logical Operators | `&&`, `||`, `!` |
| Assignment Operators | `=`, `+=`, `-=` |
| Special Symbols | `(`, `)`, `{`, `}` |
| Terminators | `;` |

## Project Structure

```text
Lexical_Analyzer/
│
├── main.c          # Main function and file handling
├── lexer.c         # Lexical analysis implementation
├── lexer.h         # Lexer function declarations
├── token.h         # Token definitions and declarations
├── sample.c        # Sample input C program
└── text.txt        # Generated lexical analysis output
```

## Requirements

- GCC Compiler
- Linux / Ubuntu / WSL environment
- Basic knowledge of C programming

## Compilation

Compile the project using GCC:

```bash
gcc main.c lexer.c
```

## Execution

Run the executable by providing a C source file as a command-line argument:

```bash
./a.out sample.c
```

The lexical analyzer processes the input file and displays the identified tokens in the terminal.

The output is also stored in `text.txt`.

## Sample Input

```c
#include <stdio.h>

int main()
{
    int x = 15;
    int y = 5;
    int sum;

    // Calculate the sum of two numbers
    sum = x + y;

    if (sum > 10)
    {
        printf("Sum is greater\n");
    }
    else
    {
        printf("Sum is smaller\n");
    }

    return 0;
}
```

## Screenshots

### Sample C Source Code

### 1. Lexical Analyzer Output – First Part

<img width="1003" alt="Lexical Analyzer Output - First Part" src="https://github.com/user-attachments/assets/0f867ddc-b1a8-412a-9e17-127b0e051776" />

### 2. Lexical Analyzer Output – Remaining Tokens

<img width="1021" alt="Lexical Analyzer Output - Remaining Tokens" src="https://github.com/user-attachments/assets/1479d361-2a61-4db5-80dc-fe137194b81d" />

## Output Format

The lexical analyzer displays the results in the following format:

| Column | Description |
|---|---|
| Line | Line number of the lexeme in the source file |
| Col | Column number where the lexeme appears |
| Lexeme | Actual character sequence identified |
| Type | Classification of the identified token |

## Author

**Name:** Anisha Anil Kadam  
