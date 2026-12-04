
/*
Name        : Anisha Anil Kadam
Student ID  : 26018_075
Start Date  : 14 Oct 2026
End Date    : 1st Nov 2026
*/

#include <stdio.h>
#include <string.h>
#include "lexer.h"
#include "token.h"

// Function declaration
int openFiles(const char *inputfile, FILE **input, FILE **txt);

int main(int argc, char *argv[])
{
    // Validate command-line arguments
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Declare file pointers
    FILE *fp, *txt;

    // Open input and output files
    if (openFiles(argv[1], &fp, &txt) != success)
    {
        printf("Failed to open the file\n");
        return failure;
    }

    // Initialize lexer and process tokens
    initLexer(fp);
    printf("\n\t\t========== LEXICAL ANALYZER ==========\n");
    processTokens(txt);

    // Close all files
    fclose(fp);
    fclose(txt);

    return success;
}

// Open input and output files
int openFiles(const char *inputfile, FILE **input, FILE **txt)
{
    // Open source file in read mode
    *input = fopen(inputfile, "r");

    if (*input == NULL)
    {
        perror("Failed to open input file");
        return failure;
    }

    // Create output text file
    *txt = fopen("text.txt", "w");

    if (*txt == NULL)
    {
        perror("File opening failed");
        fclose(*input);
        return failure;
    }

    return success;
}
