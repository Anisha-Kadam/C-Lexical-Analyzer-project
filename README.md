# C Lexical Analyzer

A simple **Lexical Analyzer written in C**. The program reads a C source file, identifies its lexemes, classifies them into token types, and displays the results in a formatted table.

## Features

- Reads a C source file supplied through the command line.
- Identifies and classifies common C tokens.
- Displays the **line number**, **column number**, **lexeme**, and **token type**.
- Handles examples of:
  - Preprocessor directives
  - Keywords and identifiers
  - Integer constants
  - String literals
  - Assignment, arithmetic, and relational operators
  - Brackets and statement terminators
- Writes the lexical analysis output to `text.txt`.
- Does not generate a `token.csv` file.

## Project Files

```text
Lexical_Analyzer/
├── main.c
├── lexer.c
├── lexer.h
├── token.h
├── sample.c
└── text.txt          # Generated output
```

## Requirements

- GCC compiler
- Linux, WSL, or another environment with a C compiler

## Compilation

Compile the source files:

```bash
gcc main.c lexer.c -o a.out
```

## Run

Pass the C source file as a command-line argument:

```bash
./a.out sample.c
```

Replace `sample.c` with the name or path of another C source file.

## Sample Input

The following sample program is used to test the lexical analyzer:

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
        printf("Sum is greater\\n");
    }
    else
    {
        printf("Sum is smaller\\n");
    }

    return 0;
}
```

## Screenshots

### Sample C source code

### Lexical analyzer output — first part

<img width="1003" height="757" alt="Screenshot 2026-12-04 100026" src="https://github.com/user-attachments/assets/0f867ddc-b1a8-412a-9e17-127b0e051776" />

### Lexical analyzer output — remaining tokens

<img width="1021" height="562" alt="Screenshot 2026-12-04 100047" src="https://github.com/user-attachments/assets/1479d361-2a61-4db5-80dc-fe137194b81d" />


## Output Format

The analyzer displays tokens in a table with these columns:

| Column | Description |
|---|---|
| Line | Line number where the lexeme appears |
| Col | Column number where the lexeme begins |
| Lexeme | Actual token text |
| Type | Token category identified by the lexer |

## Author

**Anisha Anil Kadam**  

