# DSA Assignment 1 — Expression Conversion and Evaluation

**Course:** CS F24 Afternoon  
**Topic:** Infix → Postfix conversion and evaluation using stacks

---

## Overview

This program reads an arithmetic expression in **infix notation**, converts it to **postfix (Reverse Polish) notation**, prompts the user for variable values, evaluates the expression, and prints the result.

---

## Features

- Supports binary operators: `+`, `-`, `*`, `/`  
- Supports all three bracket types: `()`, `[]`, `{}`  
- Supports integer constants  
- Supports C++ identifier-style variable names (letters, digits, underscores; cannot start with a digit)  
- Full syntax validation with descriptive error messages  
- Division-by-zero detection  
- Whitespace-tolerant input (all spaces stripped before processing)

---

## Compilation

```bash
g++ -std=c++17 -Wall -o expression_evaluator expression_evaluator.cpp
```

Requires a C++17-compatible compiler (g++ 7+ or clang++ 5+).

---

## Usage

```bash
./expression_evaluator
```

The program reads one line from **stdin** containing the infix expression.  
Variable value prompts are written to **stderr**.  
The postfix expression and final result are written to **stdout**.

### Example

```
Input (stdin):
    a + b * (c + 2)

stderr prompts:
    Enter value for a: 3
    Enter value for b: 5
    Enter value for c: 2

stdout output:
    a b c 2 + * +
    23
```

---

## Exit Codes

| Code | Meaning |
|------|---------|
| `0`  | Success |
| `1`  | Syntax error (bad expression, mismatched brackets, etc.) |
| `2`  | Runtime error (division by zero, invalid variable value) |
| `3`  | Logical error (malformed postfix — e.g. leftover operands) |

---

## Automated Testing Notes

- All intermediate prompts go to **stderr** — only postfix + result go to **stdout**.
- Input whitespace is fully stripped before parsing; the postfix output uses single spaces between tokens.
- Brackets `()`, `[]`, `{}` are all treated equivalently for grouping; mismatched types (e.g. `(a+b]`) are a syntax error.

---

## Error Examples

```bash
echo "a++b"     # Syntax error: consecutive operators
echo "+a"       # Syntax error: expression cannot start with '+'
echo "a+b]"     # Syntax error: unmatched closing bracket
echo "(a+b"     # Syntax error: unmatched opening bracket
echo "a+()"     # Syntax error: empty brackets
echo "a@b"      # Syntax error: unexpected character '@'
```

---

## File Structure

```
.
├── main.cpp   # Main source file
└── README.md                  # This file
```
