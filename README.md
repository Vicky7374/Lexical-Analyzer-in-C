# Lexical Analyzer Using C

## Project Overview

A Lexical Analyzer is the first phase of a compiler. It reads source code as input, scans it character by character, and converts it into a sequence of meaningful tokens.

This project implements a Lexical Analyzer using C programming. It identifies and classifies different tokens present in a C source program, such as keywords, identifiers, operators, constants, and special symbols. It also detects invalid tokens in the source code.

The project focuses on understanding how a compiler performs lexical analysis and how source code is broken down into individual tokens.

## Objectives

- To understand the working of the lexical analysis phase of a compiler.
- To identify and classify different C language tokens.
- To implement token recognition using C programming.
- To understand the maximal munch principle.
- To detect invalid tokens in source code.
- To gain practical experience with file handling, string manipulation, and dynamic memory allocation.

## Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Concepts:** File Handling, Pointers, Dynamic Memory Allocation, String Handling, Character Classification
- **Libraries:** stdio.h, string.h, stdlib.h, ctype.h

## Features

### 1. Keyword Detection
Identifies reserved C language keywords such as:
- int
- char
- float
- if
- else
- while
- for
- return
- switch
- case

### 2. Identifier Detection
Recognizes valid identifiers used for variable names, function names, and other user-defined names.

### 3. Operator Detection
Identifies different types of operators:
- Arithmetic operators
- Relational operators
- Logical operators
- Assignment operators
- Increment and decrement operators
- Bitwise operators
- Conditional operator

### 4. Constant Detection
Recognizes different types of constants:
- Integer constants
- Floating-point constants
- Character constants
- String literals

### 5. Special Symbol Detection
Identifies special symbols such as:
- Parentheses: `()`
- Curly braces: `{}`
- Square brackets: `[]`
- Semicolon: `;`
- Comma: `,`
- Hash symbol: `#`

### 6. Invalid Token Detection
Identifies invalid or unrecognized token patterns during lexical analysis.

### 7. Maximal Munch Principle
Uses the maximal munch principle to recognize the longest possible valid token from the input.

For example:
- `=` is an assignment operator.
- `==` is an equality operator.
- `+=` is an addition assignment operator.
- `++` is an increment operator.

The lexer checks for the longest valid operator before identifying a shorter one.

## Working Process

1. Open and read the input C source file.
2. Scan the source code character by character.
3. Skip unnecessary whitespace and handle comments.
4. Identify identifiers and check whether they are reserved keywords.
5. Recognize operators using the maximal munch principle.
6. Identify constants, literals, and special symbols.
7. Process preprocessor directives.
8. Detect invalid tokens.
9. Display the recognized tokens along with their classifications.

## Challenges Faced

During the development of this project, I faced several challenges:

- **Floating-Point Constant Recognition:** Identifying floating-point constants accurately while distinguishing them from integer constants.
- **Operator Recognition:** Handling single-character and multi-character operators using the maximal munch principle.
- **Binary and Ternary Operators:** Correctly identifying bitwise operators and conditional operators.
- **String and Character Literals:** Recognizing string literals and character constants while handling escape sequences.
- **Preprocessor Directives:** Handling preprocessor statements, especially multiline macros.
- **Invalid Token Detection:** Identifying invalid token combinations and distinguishing them from valid C language tokens.

## Learning Outcomes

Through this project, I gained practical knowledge of:

- Compiler design fundamentals.
- Lexical analysis and tokenization.
- C programming and modular programming.
- File handling and character-by-character scanning.
- String manipulation and character classification.
- Dynamic memory allocation using malloc() and realloc().
- Pointer handling and memory management.
- Maximal munch algorithm.
- Debugging and problem-solving techniques.

## Future Enhancements

- Improve support for complex C language constructs.
- Enhance error reporting with line and column numbers.
- Improve handling of preprocessor directives and multiline macros.
- Extend token validation for more C language edge cases.
- Integrate the lexical analyzer with a parser.

## Author

**Vicky Kumar**

C Programming | Embedded Systems | Firmware Development

## Acknowledgement

This project was developed as part of my C programming and Embedded Systems learning journey at **Emertxe Information Technology**.

---

*This project demonstrates the fundamental concepts of compiler design through practical implementation of a lexical analyzer in C.*
