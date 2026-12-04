// Name: Anuja Ingavale
// Student id: 075
// Start Date: 15th Oct 2026
// End Date: 31th Oct 2026


#include <stdio.h>
#include "scanner.h"

int main(int argc, char *argv[])
{
    // Validate command-line arguments
    if (argc != 2)
    {
        printf("Usage: ./a.out <input_file>\n");
        return 1;
    }

    // Open the input source file
    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL)
    {
        printf("File not opened\n");
        return 1;
    }

    // Initialize the scanner with the input file
    beginScan(fp);

    // Display token output header
    printf("\n");
    printf("+--------------------------------------------------------------+\n");
    printf("|                      LEXICAL ANALYZER                         |\n");
    printf("+--------+--------+----------------------+----------------------+\n");
    printf("| Line   | Col    | Lexeme               | Type                 |\n");
    printf("+--------+--------+----------------------+----------------------+\n");

    // Structure variable to store the returned token
    LexemeInfo token;

    // Fetch and display tokens until end of file
    while ((token = fetchLexeme()).category != END_OF_FILE)
    {
        // Get color based on token category
        const char *color = getColor(token.category);

        // Print token details with colored lexeme
        printf("| %-6d | %-6d | %s%-20s\033[0m | %-20s |\n",
               token.line,
               token.column,
               color,
               token.text,
               getCategoryName(token.category));
        // Check opening and closing brackets
        checkBracket(token);
    }

    printf("+--------+--------+----------------------+----------------------+\n");

    // Report any unmatched opening brackets
    displayBracketErrors();

    // Close the input file
    fclose(fp);

    return 0;
}
