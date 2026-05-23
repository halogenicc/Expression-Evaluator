# Expression Evaluator

A command-line arithmetic expression evaluator written in C++. It parses and evaluates mathematical expressions containing numbers, variables, and the four basic operators (`+`, `-`, `*`, `/`), with correct operator precedence, support for all bracket types, and unary minus handling.

## Features

- Supports `+`, `-`, `*`, `/` with correct operator precedence
- Handles unary minus (e.g., `-x`, `-(a + b)`)
- Accepts all bracket types: `()`, `[]`, `{}`
- Supports named variables — prompts the user to enter values at runtime
- Converts infix expressions to postfix (Reverse Polish Notation) internally using the Shunting-yard algorithm
- Detects and reports common errors: mismatched parentheses, division by zero, missing operators, and invalid tokens

## Requirements

- A C++ compiler supporting C++11 or later (e.g., `g++`, `clang++`)
- Works on Linux, macOS, and Windows (with MinGW or WSL)

## Compilation

```bash
g++ -std=c++11 -o evaluator evaluator.cpp
```

## Usage

Run the program and enter your expression when prompted:

```bash
./evaluator
```

Then type an expression and press Enter:

```
3 + 4 * 2
```

If the expression contains variables, you will be prompted to enter a value for each one:

```
a * b + c
Enter value for a: 3
Enter value for b: 4
Enter value for c: 5
```

### Example Expressions

| Expression           | Input Values         | Result |
|----------------------|----------------------|--------|
| `3 + 4 * 2`          | *(none)*             | `11`   |
| `(3 + 4) * 2`        | *(none)*             | `14`   |
| `-5 + 3`             | *(none)*             | `-2`   |
| `a * b + c`          | a=3, b=4, c=5        | `17`   |
| `{x + y} * z`        | x=2, y=3, z=4        | `20`   |
| `[a + b] / [c - d]`  | a=10, b=2, c=8, d=2  | `2`    |

## Error Handling

The program reports the following errors and exits with a non-zero code:

| Error Type             | Example Input        | Message                                          |
|------------------------|----------------------|--------------------------------------------------|
| Empty expression       | *(blank line)*       | `Syntax error: empty expression`                 |
| Unknown character      | `3 @ 2`              | `Syntax error: unknown character '@'`            |
| Mismatched parentheses | `(3 + 2`             | `Syntax error: mismatched parentheses`           |
| Missing operator       | `3 4`                | `Syntax error: missing operator between '3' and '4'` |
| Division by zero       | `5 / 0`              | `Logical error: division by zero`                |
| Undefined variable     | *(skipped input)*    | `Runtime error: variable 'x' not found`          |

## How It Works

1. **Normalization** — `[`, `]`, `{`, `}` are replaced with `(` and `)` so all bracket types are handled uniformly.
2. **Tokenization** — the input string is split into numbers, variable names, operators, and parentheses. A leading or context-dependent `-` is converted to the special unary token `~`.
3. **Validation** — basic structural checks are applied before conversion, such as detecting consecutive operands or expressions that start or end with an operator.
4. **Shunting-yard Algorithm** — tokens are converted from infix to postfix notation using an operator stack, respecting precedence rules.
5. **Evaluation** — the postfix expression is evaluated using an operand stack, substituting variable values provided by the user at runtime.

## File Structure

```
.
├── evaluator.cpp   # Full source code
└── README.md       # This file
```
