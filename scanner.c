#include <stdio.h>
#include "scanner.h"

// Global variables used by the scanner
FILE *sourceFile;
int lineNo = 1;
int columnNo = 0;
int currentChar;
static char stack[100];
static int top = -1;

// Initialize the scanner with the input file
void beginScan(FILE *fp)
{
    sourceFile = fp;
    lineNo = 1;
    columnNo = 0;

    currentChar = fgetc(sourceFile);
}

// Return the name of the token category
const char *getCategoryName(LexemeType category)
{
    switch (category)
    {
    case KEYWORD:
        return "KEYWORD";
    case IDENTIFIER:
        return "IDENTIFIER";
    case ARITHMETIC_OPERATOR:
        return "ARITHMETIC_OPERATOR";
    case RELATIONAL_OPERATOR:
        return "RELATIONAL_OPERATOR";
    case LOGICAL_OPERATOR:
        return "LOGICAL_OPERATOR";
    case ASSIGNMENT_OPERATOR:
        return "ASSIGNMENT_OPERATOR";
    case BITWISE_OPERATOR:
        return "BITWISE_OPERATOR";
    case UNARY_OPERATOR:
        return "UNARY_OPERATOR";
    case PREPROCESSOR:
        return "PREPROCESSOR";
    case SYMBOL:
        return "SYMBOL";
    case INTEGER_CONSTANT:
        return "INTEGER_CONSTANT";
    case FLOAT_CONSTANT:
        return "FLOAT_CONSTANT";
    case STRING_LITERAL:
        return "STRING_LITERAL";
    case CHARACTER_CONSTANT:
        return "CHARACTER_CONSTANT";
    case INVALID_TOKEN:
        return "INVALID_TOKEN";
    case END_OF_FILE:
        return "END_OF_FILE";
    case OPENING_BRACKET:
        return "OPENING_BRACKET";
    case CLOSING_BRACKET:
        return "CLOSING_BRACKET";
    case DOT_OPERATOR:
        return "DOT_OPERATOR";
    case ELLIPSIS:
        return "ELLIPSIS";
    case TERMINATOR:
        return "TERMINATOR";
    case ARROW_OPERATOR:
        return "ARROW_OPERATOR";
    case SEPARATOR:
        return "SEPARATOR";
    default:
        return "UNKNOWN";
    }
}

// Read the current character and move to the next character
int readChar(void)
{
    int ch = currentChar;

    // Update line and column positions
    if (ch == '\n')
    {
        lineNo++;
        columnNo = 0;
    }
    else if (ch != EOF)
    {
        columnNo++;
    }

    currentChar = fgetc(sourceFile);

    return ch;
}

// Return the current character without consuming it
int peekChar(void)
{
    return currentChar;
}

// Skip whitespace characters
void skipSpaces(void)
{
    int ch;

    while ((ch = peekChar()) == ' ' || ch == '\t' ||
           ch == '\n' || ch == '\r')
    {
        readChar();
    }
}

// Check whether a character is a letter or underscore
int isLetter(int ch)
{
    return ((ch >= 'a' && ch <= 'z') ||
            (ch >= 'A' && ch <= 'Z') ||
            ch == '_');
}

// Check whether a character is a digit
int isDigit(int ch)
{
    return (ch >= '0' && ch <= '9');
}

// Read an identifier or keyword
void readWord(char word[])
{
    int i = 0;
    int ch;

    while (isLetter(peekChar()) ||
           (peekChar() >= '0' && peekChar() <= '9'))
    {
        ch = readChar();

        if (i < MAX_SIZE - 1)
        {
            word[i++] = ch;
        }
    }

    word[i] = '\0';
}

// Read hexadecimal, octal or decimal integer constants
void readNumber(char num[])
{
    int i = 0;

    // Check for hexadecimal prefix
    if (peekChar() == '0')
    {
        num[i++] = readChar();

        if (peekChar() == 'x' || peekChar() == 'X')
        {
            num[i++] = readChar();

            // Read hexadecimal digits
            while ((peekChar() >= '0' && peekChar() <= '9') ||
                   (peekChar() >= 'a' && peekChar() <= 'f') ||
                   (peekChar() >= 'A' && peekChar() <= 'F'))
            {
                if (i < MAX_SIZE - 1)
                    num[i++] = readChar();
                else
                    readChar();
            }

            num[i] = '\0';
            return;
        }

        // Check for octal constants starting with zero
        if (peekChar() >= '0' && peekChar() <= '7')
        {
            while (peekChar() >= '0' && peekChar() <= '7')
            {
                if (i < MAX_SIZE - 1)
                    num[i++] = readChar();
                else
                    readChar();
            }

            num[i] = '\0';
            return;
        }
    }

    // Read decimal digits
    while (isDigit(peekChar()))
    {
        if (i < MAX_SIZE - 1)
            num[i++] = readChar();
        else
            readChar();
    }

    num[i] = '\0';
}

// Check whether the given word is a C keyword
int isKeyword(char word[])
{
    char keywords[][10] =
        {
            "auto", "break", "case", "char",
            "const", "continue", "default", "do",
            "double", "else", "enum", "extern",
            "float", "for", "goto", "if",
            "int", "long", "register", "return",
            "short", "signed", "sizeof", "static",
            "struct", "switch", "typedef", "union",
            "unsigned", "void", "volatile", "while"};

    // Compare the input word with all 32 C keywords
    for (int i = 0; i < 32; i++)
    {
        int j = 0;

        while (word[j] == keywords[i][j] && word[j] != '\0')
        {
            j++;
        }

        if (word[j] == '\0' && keywords[i][j] == '\0')
        {
            return 1;
        }
    }

    return 0;
}

// Identify and return the next token from the source file
LexemeInfo fetchLexeme(void)
{
    LexemeInfo token;

    token.text[0] = '\0';
    token.line = lineNo;
    token.column = columnNo + 1;
    token.category = INVALID_TOKEN;

    // Ignore whitespace before identifying the next token
    skipSpaces();

    token.line = lineNo;
    token.column = columnNo + 1;

    // Check for end of file
    if (peekChar() == EOF)
    {
        token.category = END_OF_FILE;
        return token;
    }

    // Read preprocessor directives as a single token
    else if (peekChar() == '#')
    {
        int i = 0;

        while (peekChar() != '\n' && peekChar() != '\r' && peekChar() != EOF)
        {
            if (i < MAX_SIZE - 1)
            {
                token.text[i++] = readChar();
            }
            else
            {
                readChar();
            }
        }

        token.text[i] = '\0';
        token.category = PREPROCESSOR;
    }

    // Identify keywords and identifiers
    else if (isLetter(peekChar()))
    {
        readWord(token.text);

        if (isKeyword(token.text))
            token.category = KEYWORD;
        else
            token.category = IDENTIFIER;
    }

    // Identify integer and floating-point constants
    else if (isDigit(peekChar()))
    {
        readNumber(token.text);

        if (peekChar() == '.')
        {
            int i = 0;

            while (token.text[i] != '\0')
                i++;

            token.text[i++] = readChar();

            while (isDigit(peekChar()))
            {
                if (i < MAX_SIZE - 1)
                    token.text[i++] = readChar();
                else
                    readChar();
            }

            token.text[i] = '\0';
            token.category = FLOAT_CONSTANT;
        }
        else
        {
            token.category = INTEGER_CONSTANT;
        }
    }

    // Check division, division assignment, and comments
    else if (peekChar() == '/')
    {
        // Skip comment if the slash starts a comment
        if (skipComment())
        {
            return fetchLexeme();
        }

        // Read the first slash
        token.text[0] = readChar();

        // Check for division assignment operator (/=)
        if (peekChar() == '=')
        {
            token.text[1] = readChar();
            token.text[2] = '\0';
            token.category = ASSIGNMENT_OPERATOR;
        }
        else
        {
            // Otherwise, identify it as division operator (/)
            token.text[1] = '\0';
            token.category = ARITHMETIC_OPERATOR;
        }
    }

    // Identify semicolon as a terminator
    else if (peekChar() == ';')
    {
        token.text[0] = readChar();
        token.text[1] = '\0';
        token.category = TERMINATOR;
    }

    // Identify comma as a separator
    else if (peekChar() == ',')
    {
        token.text[0] = readChar(); // Read comma
        token.text[1] = '\0';       // Terminate the string
        token.category = SEPARATOR; // Assign separator category
    }

    // Identify symbols and brackets
    else if (isSymbol(peekChar()))
    {
        int ch = readChar();

        token.text[0] = ch;
        token.text[1] = '\0';

        if (ch == '(' || ch == '{' || ch == '[')
            token.category = OPENING_BRACKET;
        else if (ch == ')' || ch == '}' || ch == ']')
            token.category = CLOSING_BRACKET;
        else
            token.category = SYMBOL;
    }

    // Identify dot and ellipsis operators
    else if (peekChar() == '.')
    {
        int first = readChar();

        token.text[0] = first;
        token.text[1] = '\0';

        if (peekChar() == '.')
        {
            token.text[1] = readChar();

            if (peekChar() == '.')
            {
                token.text[2] = readChar();
                token.text[3] = '\0';
                token.category = ELLIPSIS;
            }
            else
            {
                token.category = INVALID_TOKEN;
            }
        }
        else
        {
            token.category = DOT_OPERATOR;
        }
    }

    // Identify arithmetic, relational, logical and other operators
    else if (isOperator(peekChar()))
    {
        int first = readChar();
        int second = peekChar();

        token.text[0] = first;
        token.text[1] = '\0';

        // Check three-character operators: <<= and >>=
        if ((first == '<' || first == '>') &&
            second == first)
        {
            token.text[1] = readChar();

            if (peekChar() == '=')
            {
                token.text[2] = readChar();
                token.text[3] = '\0';
                token.category = ASSIGNMENT_OPERATOR;
            }
            else
            {
                token.text[2] = '\0';
                token.category = BITWISE_OPERATOR;
            }
        }

        // Check two-character operators
        else if ((first == '+' && (second == '+' || second == '=')) ||
                 (first == '-' && (second == '-' || second == '=' || second == '>')) ||
                 ((first == '*' || first == '%' || first == '=' ||
                   first == '!' || first == '<' || first == '>' ||
                   first == '&' || first == '|' || first == '^') &&
                  second == '=') ||
                 (first == '&' && second == '&') ||
                 (first == '|' && second == '|'))
        {
            token.text[1] = readChar();
            token.text[2] = '\0';

            // Identify arrow operator
            if (first == '-' && token.text[1] == '>')
            {
                token.category = ARROW_OPERATOR;
            }
            else if (first == '+' || first == '-')
            {
                if (token.text[1] == '+' || token.text[1] == '-')
                    token.category = UNARY_OPERATOR;
                else
                    token.category = ASSIGNMENT_OPERATOR;
            }
            else if (token.text[1] == '=')
            {
                if (first == '&' || first == '|' || first == '^')
                    token.category = ASSIGNMENT_OPERATOR;
                else
                    token.category = (first == '<' || first == '>' ||
                                      first == '!' || first == '=')
                                         ? RELATIONAL_OPERATOR
                                         : ASSIGNMENT_OPERATOR;
            }
            else if (first == '&' || first == '|')
            {
                token.category = LOGICAL_OPERATOR;
            }
            else if (first == '-')
            {
                token.category = SYMBOL;
            }
        }
        else
        {
            // Classify single-character operators
            if (first == '<' || first == '>')
                token.category = RELATIONAL_OPERATOR;
            else if (first == '=')
                token.category = ASSIGNMENT_OPERATOR;
            else if (first == '!')
                token.category = UNARY_OPERATOR;
            else if (first == '&' || first == '|' || first == '^' || first == '~')
                token.category = BITWISE_OPERATOR;
            else if (first == '+' || first == '-' ||
                     first == '*' || first == '/' || first == '%')
                token.category = ARITHMETIC_OPERATOR;
            else
                token.category = INVALID_TOKEN;
        }
    }

    // Identify string literals
    else if (peekChar() == '"')
    {
        if (readString(token.text))
            token.category = STRING_LITERAL;
        else
            token.category = INVALID_TOKEN;
    }

    // Identify character constants
    else if (peekChar() == '\'')
    {
        if (readCharacter(token.text))
            token.category = CHARACTER_CONSTANT;
        else
            token.category = INVALID_TOKEN;
    }

    // Handle unrecognized characters
    else
    {
        token.text[0] = readChar();
        token.text[1] = '\0';
        token.category = INVALID_TOKEN;
    }

    return token;
}

// Check whether a character is a symbol or bracket
int isSymbol(int ch)
{
    return (ch == '(' || ch == ')' ||
            ch == '{' || ch == '}' ||
            ch == '[' || ch == ']' ||
            ch == ',' || ch == ';' ||
            ch == '?' || ch == ':');
}

// Check whether a character is an operator
int isOperator(int ch)
{
    return (ch == '+' || ch == '-' ||
            ch == '*' || ch == '/' ||
            ch == '%' || ch == '=' ||
            ch == '<' || ch == '>' ||
            ch == '!' || ch == '&' ||
            ch == '|' || ch == '^' ||
            ch == '~');
}

// Read a string literal, including escaped characters
int readString(char str[])
{
    int i = 0;
    int ch;

    str[i++] = readChar(); // Read opening double quote

    while ((ch = peekChar()) != EOF && ch != '"' && ch != '\n')
    {
        ch = readChar();

        if (i < MAX_SIZE - 2)
        {
            str[i++] = ch;
        }

        // Handle escape sequences such as \n, \t and \"
        if (ch == '\\' && peekChar() != EOF)
        {
            ch = readChar();

            if (i < MAX_SIZE - 2)
            {
                str[i++] = ch;
            }
        }
    }

    // Check for closing double quote
    if (peekChar() == '"')
    {
        str[i++] = readChar();
        str[i] = '\0';
        return 1;
    }

    str[i] = '\0';
    return 0;
}

// Read a character constant, including escaped characters
int readCharacter(char str[])
{
    int i = 0;
    int ch;

    str[i++] = readChar(); // Read opening single quote

    ch = peekChar();

    if (ch == EOF || ch == '\n' || ch == '\'')
    {
        str[i] = '\0';
        return 0;
    }

    ch = readChar();
    str[i++] = ch;

    // Handle escape sequences such as '\n' and '\t'
    if (ch == '\\')
    {
        if (peekChar() == EOF || peekChar() == '\n')
        {
            str[i] = '\0';
            return 0;
        }

        str[i++] = readChar();
    }

    // Check for closing single quote
    if (peekChar() == '\'')
    {
        str[i++] = readChar();
        str[i] = '\0';
        return 1;
    }

    str[i] = '\0';
    return 0;
}

// Skip single-line and multi-line comments
int skipComment(void)
{
    if (peekChar() != '/')
    {
        return 0;
    }

    readChar();

    // Skip single-line comment
    if (peekChar() == '/')
    {
        while (peekChar() != EOF && peekChar() != '\n')
        {
            readChar();
        }

        return 1;
    }

    // Skip multi-line comment
    if (peekChar() == '*')
    {
        readChar();

        while (peekChar() != EOF)
        {
            if (readChar() == '*' && peekChar() == '/')
            {
                readChar();
                return 1;
            }
        }

        return 1;
    }

    return 0;
}
void checkBracket(LexemeInfo token)
{
    if (token.category == OPENING_BRACKET)
    {
        if (top < 99)
            stack[++top] = token.text[0];
    }
    else if (token.category == CLOSING_BRACKET)
    {
        if (top == -1)
        {
            printf("Error: Unmatched closing bracket '%c' at line %d\n",
                   token.text[0], token.line);
        }
        else if ((stack[top] == '(' && token.text[0] == ')') ||
                 (stack[top] == '{' && token.text[0] == '}') ||
                 (stack[top] == '[' && token.text[0] == ']'))
        {
            top--;
        }
        else
        {
            printf("Error: Mismatched bracket '%c' at line %d\n",
                   token.text[0], token.line);

            char expected;

            if (token.text[0] == ')')
                expected = '(';
            else if (token.text[0] == '}')
                expected = '{';
            else
                expected = '[';

            int i = top;

            while (i >= 0 && stack[i] != expected)
                i--;

            if (i >= 0)
                top = i - 1;
            else if (top >= 0)
                top--;
        }
    }
}

void displayBracketErrors(void)
{
    while (top >= 0)
    {
        printf("Error: Unmatched opening bracket '%c'\n", stack[top]);
        top--;
    }
}

// Return terminal color based on token category
const char *getColor(LexemeType type)
{
    switch (type)
    {
    case KEYWORD:
        return "\033[1;36m"; // Cyan for keywords

    case IDENTIFIER:
        return "\033[1;34m"; // Blue for identifiers

    case ARITHMETIC_OPERATOR:
    case RELATIONAL_OPERATOR:
    case LOGICAL_OPERATOR:
    case ASSIGNMENT_OPERATOR:
    case BITWISE_OPERATOR:
    case UNARY_OPERATOR:
    case ARROW_OPERATOR:
        return "\033[1;33m"; // Yellow for operators

    case INTEGER_CONSTANT:
    case FLOAT_CONSTANT:
        return "\033[1;32m"; // Green for constants

    case STRING_LITERAL:
    case CHARACTER_CONSTANT:
        return "\033[1;33m"; // Yellow for string and character literals

    case SYMBOL:
    case OPENING_BRACKET:
    case CLOSING_BRACKET:
    case TERMINATOR:
    case SEPARATOR:
    case DOT_OPERATOR:
    case ELLIPSIS:
        return "\033[1;35m"; // Magenta for symbols and brackets

    case PREPROCESSOR:
        return "\033[1;36m"; // Cyan for preprocessor directives

    case INVALID_TOKEN:
        return "\033[1;31m"; // Red for invalid tokens

    default:
        return "\033[0m"; // Default terminal color
    }
}