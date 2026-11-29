#ifndef COMMON_H
#define COMMON_H
#include <string>
#include <memory>
#include <vector>




enum TokenType {
    TOKEN_EOF = 0,
    TOKEN_ERROR,
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_ASSIGN_OP,
    TOKEN_ADDITION,
    TOKEN_SUBTRACTION,
    TOKEN_MULTIPLICATION,
    TOKEN_DIVISION,
    TOKEN_INCREMENT,
    TOKEN_DECREMENT,
    TOKEN_COMMENT,
    TOKEN_INCREMENT_BY,
    TOKEN_DECREMENT_BY,
    TOKEN_MULTIPLY_ASSIGN,
    TOKEN_DIVIDE_ASSIGN,
    TOKEN_LESS_THAN,
    TOKEN_GREATER_THAN,
    TOKEN_SHIFT_RIGHT,
    TOKEN_SHIFT_LEFT,
    TOKEN_LESS_THAN_ASSIGN,
    TOKEN_GREATER_THAN_ASSIGN, 
    TOKEN_MODULO,
    TOKEN_MODULO_ASSIGN,
    TOKEN_LEFT_PARENTHESIS,
    TOKEN_RIGHT_PARENTHESIS,
    TOKEN_LEFT_CURLYBRACE,
    TOKEN_RIGHT_CURLYBRACE,
    TOKEN_LEFT_BRACKET,
    TOKEN_RIGHT_BRACKET,
    TOKEN_NOT,
    TOKEN_NOT_EQUAL,
    TOKEN_SEMICOLON,
    TOKEN_EQUALITY, 
    TOKEN_COMA, 
    TOKEN_DOT,
    TOKEN_ARROW, 
    TOKEN_QUESTION, 
    TOKEN_COLON, 
    TOKEN_ELIPSIS,
    TOKEN_STRING,
};



struct Token {
    TokenType type;
    std::string lexeme;
    int line = 0;
};
void initLexer(const std::string& source);
Token getNextTokenFromLexer();

struct ASTNode {
    virtual ~ASTNode() = default;
};
struct StatementNode : ASTNode {};
struct ExpressionNode : ASTNode {};   
struct LiteralNode : ASTNode {
    std::string value;
    LiteralNode(std::string val) : value(val) {}
};
struct VariableAccessNode : ASTNode {
    std::string name;
    VariableAccessNode(std::string n) : name(n) {}
};
struct BinaryOpNode : ASTNode {
    std::string op;
    std::unique_ptr<ASTNode> left;
    std::unique_ptr<ASTNode> right;
    BinaryOpNode(std::string o, std::unique_ptr<ASTNode> l, std::unique_ptr<ASTNode> r)
        : op(o), left(std::move(l)), right(std::move(r)) {}
};
struct VarDeclNode : ASTNode {
    std::string type;
    std::string name;
    std::unique_ptr<ASTNode> initializer;
    VarDeclNode(std::string t, std::string n, std::unique_ptr<ASTNode> init)
        : type(t), name(n), initializer(std::move(init)) {}
};
struct ReturnNode : ASTNode {
    std::unique_ptr<ASTNode> expression;
    ReturnNode(std::unique_ptr<ASTNode> expr)
        : expression(std::move(expr)) {}
};
struct BlockNode : ASTNode {
    std::vector<std::unique_ptr<ASTNode>> statements;
};                     

#endif

