#ifndef TOKEN_H
#define TOKEN_H

#define MAX_SIZE 100

// Different types of tokens recognized by the lexical analyzer
typedef enum
{
    KEYWORD,
    IDENTIFIER,

    // Operators
    ARITHMETIC_OPERATOR,
    RELATIONAL_OPERATOR,
    LOGICAL_OPERATOR,
    ASSIGNMENT_OPERATOR,
    BITWISE_OPERATOR,
    UNARY_OPERATOR,
    ARROW_OPERATOR,

    PREPROCESSOR,
    SYMBOL,
    SEPARATOR,

    // Brackets
    OPENING_BRACKET,
    CLOSING_BRACKET,

    // Constants and literals
    INTEGER_CONSTANT,
    FLOAT_CONSTANT,
    STRING_LITERAL,
    CHARACTER_CONSTANT,

    // Special token categories
    INVALID_TOKEN,
    END_OF_FILE,
    DOT_OPERATOR,
    ELLIPSIS,
    TERMINATOR

} LexemeType;

// Stores information about each recognized token
typedef struct
{
    char text[MAX_SIZE];  // Token text
    LexemeType category;  // Token category
    int line;             // Line number
    int column;           // Column number
} LexemeInfo;

#endif