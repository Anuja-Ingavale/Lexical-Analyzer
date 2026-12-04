# 🔍 Lexical Analyzer Using C

## 📌 Project Overview

A Lexical Analyzer is the first phase of a compiler. It reads source code character by character, identifies meaningful sequences called **lexemes**, and classifies them into different token categories.

This project implements a Lexical Analyzer using C programming. It scans a C source file, identifies tokens, displays their categories along with line and column positions, and detects unmatched or mismatched brackets.

## 🛠️ Tools and Technologies

- **Programming Language:** C
- **Compiler:** GCC
- **Concepts:** File Handling, Strings, Arrays, Pointers, Structures, Enumerations, Stack
- **Platform:** Linux

## ✨ Features

- Identifies 32 C keywords.
- Recognizes identifiers.
- Classifies arithmetic, relational, logical, assignment, bitwise, unary, and arrow operators.
- Recognizes decimal, octal, and hexadecimal integer constants.
- Identifies floating-point constants.
- Recognizes string literals and character constants.
- Handles escape sequences.
- Identifies preprocessor directives.
- Skips single-line and multi-line comments.
- Recognizes symbols, separators, brackets, terminators, dot operators, and ellipsis.
- Tracks line and column positions of tokens.
- Detects unmatched and mismatched brackets using a stack.
- Displays token categories with colored terminal output.
- Identifies invalid tokens.

## 📂 Project Structure

```text
Lexical_Analyzer/
│
├── main.c
├── scanner.c
├── scanner.h
├── token.h
├── test.c
│
└── a.out
```

### File Description

| File        | Description                                                                            |
| ----------- | -------------------------------------------------------------------------------------- |
| `main.c`    | Handles command-line arguments, opens the input file, and displays token information.  |
| `scanner.c` | Implements scanning logic, token identification, classification, and bracket checking. |
| `scanner.h` | Contains scanner function declarations.                                                |
| `token.h`   | Defines token categories and the `LexemeInfo` structure.                               |
| `test.c`    | Contains sample C source code used to test different token types.                      |

## ⚙️ Working Principle

The lexical analyzer reads the input source file character by character and groups characters into meaningful lexemes.

### 🔹 Tokenization Process

1. Validate command-line arguments.
2. Open the input C source file.
3. Initialize the scanner.
4. Skip whitespace characters.
5. Identify keywords and identifiers.
6. Recognize integer and floating-point constants.
7. Identify operators and symbols.
8. Recognize string literals and character constants.
9. Skip single-line and multi-line comments.
10. Identify preprocessor directives.
11. Classify each lexeme into its respective token category.
12. Track the line and column position of each token.
13. Check opening and closing brackets.
14. Display token information in a formatted table.

## 🧩 Token Categories

| Category             | Examples                                           |               |    |
| -------------------- | -------------------------------------------------- | ------------- | -- |
| Keywords             | `int`, `return`, `if`, `while`                     |               |    |
| Identifiers          | `main`, `count`, `value`                           |               |    |
| Arithmetic Operators | `+`, `-`, `*`, `/`, `%`                            |               |    |
| Relational Operators | `<`, `>`, `==`, `!=`, `>=`                         |               |    |
| Logical Operators    | `&&`, \`                                           |               | \` |
| Assignment Operators | `=`, `+=`, `/=`, `<<=`                             |               |    |
| Bitwise Operators    | `&`, \`                                            | `, `^`, `\~\` |    |
| Unary Operators      | `++`, `--`, `!`                                    |               |    |
| Integer Constants    | `123`, `0123`, `0x1A`                              |               |    |
| Float Constants      | `12.45`                                            |               |    |
| String Literals      | `"Hello\nWorld"`                                   |               |    |
| Character Constants  | `'\n'`, `'\t'`, `'\\'`                             |               |    |
| Preprocessor         | `#include <stdio.h>`                               |               |    |
| Brackets             | `()`, `{}`, `[]`                                   |               |    |
| Other Tokens         | Separators, symbols, terminators, dot and ellipsis |               |    |

## 🧪 Test Cases

The `test.c` file is used to test different types of C tokens.

- **Integer Formats:** Decimal (`123`), octal (`0123`), and hexadecimal (`0x1A`).
- **Floating-Point Values:** Decimal floating-point values such as `12.45`.
- **Assignment Operators:** `+=`, `/=`, `%=`, `<<=`, `>>=`.
- **Logical and Relational Operators:** `!=`, `&&`, `>=`.
- **Bitwise Operators:** `|`, `^`.
- **Ternary Operator:** `? :`.
- **Escape Sequences:** `'\n'`, `'\t'`, `'\\'`.
- **String Literals:** `"Hello\nWorld"`.
- **Bracket Matching:** Opening and closing brackets in expressions and statements.

## 💻 Compilation and Execution

**Compile the source files:**

```bash
gcc main.c scanner.c -o a.out
```

**Run the lexical analyzer:**

```bash
./a.out test.c
```

Replace `test.c` with the path of any input C source file.

## 🖥️ Project Output

The following screenshots demonstrate the actual terminal output of the Lexical Analyzer.

### Screenshot 1

<img width="383" height="358" alt="Screenshot 2026-12-04 211134" src="https://github.com/user-attachments/assets/af3b9781-081e-4816-8144-da47e07ad33c" />


### Screenshot 2

<img width="388" height="361" alt="Screenshot 2026-12-04 211235" src="https://github.com/user-attachments/assets/1b0c8918-b800-4d2f-ba8a-2edb44a03956" />


## 🔎 Bracket Validation

The project uses a stack to check bracket matching.

- Pushes opening brackets onto the stack.
- Checks closing brackets against the most recent opening bracket.
- Detects unmatched closing brackets.
- Detects mismatched brackets.
- Reports unmatched opening brackets after scanning the source file.

## ⚡ Challenges and Key Learnings

### Challenges

- Handling different types of operators, including multi-character operators.
- Distinguishing keywords from identifiers.
- Recognizing integer constants in different number formats.
- Handling escape sequences in strings and character constants.
- Maintaining accurate line and column positions.
- Implementing bracket matching using a stack.

### Key Learnings

- Understanding the role of lexical analysis in compiler design.
- Developing character-by-character scanning logic.
- Classifying tokens using enumerations.
- Applying file handling and string manipulation in C.
- Implementing stack-based bracket validation.
- Improving debugging and problem-solving skills.

## 🚀 Future Enhancements

- Improve validation of numeric constants.
- Add support for scientific notation.
- Extend recognition of additional C language token patterns.
- Improve error reporting with detailed diagnostic messages.
- Support more complex source-code constructs.

## 👩‍💻 Developed By

**Anuja Ingavale**

Electronics and Telecommunication Engineering

[GitHub Profile](https://github.com/Anuja-Ingavale)
