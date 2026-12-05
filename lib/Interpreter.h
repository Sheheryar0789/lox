#pragma once
#include <variant>
#include <string>
#include "Expression.h"

using Object = variant<monostate, string, double, bool>;

class RuntimeError : public runtime_error{
    public:
    Token token;
    RuntimeError(Token token, string message) : runtime_error(message), token(token) {}
};

class Interpreter : public Visitor {
    public:
    
    Object evaluate(Pointer& expr);
    string stringyfy(Object object);
    bool isTruthy(Object object);
    bool isEqual(Object a, Object b);
    void checkNumberOperand(Token op, Object operand);
    void checkNumberOperands(Token op, Object operand1, Object operand2);
    
    Object visitLiteralExpr(Literal& expr) override;
    Object visitGroupingExpr(Grouping& expr) override;
    Object visitUnaryExpr(Unary& expr) override;
    Object visitBinaryExpr(Binary& expr) override;

    void interpret(Pointer& expr);
};