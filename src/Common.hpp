#ifndef COMMON_H
#define COMMON_H
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include "IR.hpp"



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

using symbolTable = std::unordered_map<std::string, std::string>;

struct ASTNode {
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
    virtual std::string analyze(symbolTable& table) = 0;
    virtual std::string generateIR(IRContext& ctx) = 0;
};

struct StatementNode : ASTNode {};

struct ExpressionNode : ASTNode {};
   
struct LiteralNode : ASTNode {
    std::string value;
    std::string type;
    LiteralNode(std::string val, std::string type) : value(val), type(type) {}
    std::string analyze(symbolTable& table) override {return type;}
    std::string generateIR(IRContext& ctx) override {return value;}
    void print(int indent = 0)const override {
        std::cout << std::string(indent, ' ') << "Literal(" << value <<")\n";
    }
    
};

struct VariableAccessNode : ASTNode {
    std::string name;
    VariableAccessNode(std::string n) : name(n) {}
    std::string analyze(symbolTable& table) override {if (table.find(name) == table.end()) {
        throw std::runtime_error("Semantic Error: Undeclared variable'" + name +"'");
    }   
    return table[name];
    }
    std::string generateIR(IRContext& ctx) override {return name;}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "VarAccess(" << name <<")\n";
    }
     
};

struct BinaryOpNode : ASTNode {
    std::string op;
    std::unique_ptr<ASTNode> left;
    std::unique_ptr<ASTNode> right;
    BinaryOpNode(std::string o, std::unique_ptr<ASTNode> l, std::unique_ptr<ASTNode> r)
        : op(o), left(std::move(l)), right(std::move(r)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "BinaryOp(" << op <<")\n";
        left -> print(indent + 2);
        right -> print(indent + 2);
    }
    std::string analyze(symbolTable& table) override {
        std::string leftType = left -> analyze(table);
        std::string rightType = right -> analyze(table);
        if (leftType != rightType) {
            throw std::runtime_error("Type mismatch in Binary operation");
        }
        return leftType;
    }
    std::string generateIR(IRContext& ctx) override {
        std::string leftVal = left -> generateIR(ctx);
        std::string rightVal = right -> generateIR(ctx);
        if (op == "=") {
            ctx.emit(IR_ASSIGN, rightVal, "", leftVal);
            return leftVal;
        }
        static const std::unordered_map<std::string, IROp> opMap = {
            {"+", IR_ADD},
            {"-", IR_SUB},
            {"*", IR_MUL},
            {"/", IR_DIV},
        };
        auto it = opMap.find(op);
        if (it == opMap.end()) {throw std::runtime_error("Unsupported binary operator:" + op);}
        std::string temp = ctx.newTemp();
        ctx.emit(it -> second, leftVal, rightVal, temp);
        return temp;
    }
};


struct VarDeclNode : ASTNode {
    std::string type;
    std::string name;
    std::unique_ptr<ASTNode> initializer;
    VarDeclNode(std::string t, std::string n, std::unique_ptr<ASTNode> init)
        : type(t), name(n), initializer(std::move(init)) {}
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "VarDecl(" << type << " " << name <<")\n";
        if (initializer) {
            initializer -> print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        if (table.find(name) != table.end()) {
           throw std::runtime_error("Variable already declared:" + name);
        }
        if (initializer) {
            std::string initType = initializer -> analyze(table);    
        if (initType != type) {
            throw std::runtime_error ("Type mismatch in variable initialization");    
        }
        }
        table[name] = type;
        return type;
    }
    std::string generateIR(IRContext& ctx) override {
        if (initializer) {
            std::string initVal = initializer -> generateIR(ctx);
            ctx.emit(IR_ASSIGN, initVal, "", name);
        }
        return name;
    }        
};

struct ReturnNode : ASTNode {
    std::unique_ptr<ASTNode> expression;
    ReturnNode(std::unique_ptr<ASTNode> expr)
        : expression(std::move(expr)) {}
    void print (int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "Return() \n"; 
        if (expression) {
            expression -> print(indent + 2);
        }
    }    
    std::string analyze(symbolTable& table) override {
        if (expression) {
           return expression -> analyze(table);
        }
        return "void";        
    }
    std::string generateIR(IRContext& ctx) override {
        if (expression) {
            std::string exprVal = expression -> generateIR(ctx);
            ctx.emit(IR_RETURN, exprVal, "", "");
        }else{
             ctx.emit(IR_RETURN, "", "", ""); 
         }
         return "";
     }      
};

struct BlockNode : ASTNode {
    std::vector<std::unique_ptr<ASTNode>> statements;
    void print(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "Block\n";
        for (const auto& stmt : statements) {
            if (stmt) stmt->print(indent + 2);
        }
    }
    std::string analyze(symbolTable& table) override {
        for(const auto& stmt : statements) {
            if(stmt) {
                stmt -> analyze(table);
            }
        }
        return "void";
    }
    std::string generateIR(IRContext& ctx) override {
        for (const auto& stmt : statements) {
            if (stmt) {
                stmt -> generateIR(ctx);
            }
        }
        return "";        
    }    
};
                     

#endif

