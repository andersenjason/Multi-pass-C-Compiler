# Multi-pass C-Compiler

A multi-pass C compiler written in C++ (work in progress).

## Current Status
The front-end foundation is currently implemented:
* **`common.hpp`:** Shared definitions, token structures, and core utilities.
* **Lexer:** Tokenizes raw C source code into keywords, identifiers, literals, and operators.
* **Parser:** Builds an Abstract Syntax Tree (AST) from the token stream.

## Roadmap
- [x] Lexical analysis (Lexer)
- [x] Syntax analysis & AST generation (Parser)
- [ ] Semantic analysis & type checking
- [ ] Code generation
