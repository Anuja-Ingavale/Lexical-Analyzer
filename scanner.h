#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>
#include "token.h"

/* Scanner initialization */
void beginScan(FILE *fp);

/* Token fetching */
LexemeInfo fetchLexeme(void);
const char *getCategoryName(LexemeType category);

/* Character handling */
int readChar(void);
int peekChar(void);
void skipSpaces(void);

/* Character checking */
int isLetter(int ch);
int isDigit(int ch);
int isSymbol(int ch);
int isOperator(int ch);

/* Reading tokens */
void readWord(char word[]);
void readNumber(char num[]);
int readString(char str[]);
int readCharacter(char str[]);

/* Comment handling */
int skipComment(void);

/* Bracket checking */
void checkBracket(LexemeInfo token);
void displayBracketErrors(void);

// Get color code based on token category
const char *getColor(LexemeType type);
#endif