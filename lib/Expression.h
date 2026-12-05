#pragma once

#include <iostream>
#include <variant>
#include <string>
#include <any>
#include <memory>

#include "Token.h"

class Expr;
class Binary;
class Grouping;
class Unary;
class Literal;
class Visitor;

using namespace std;
using Object = variant<monostate, string, double, bool>;
using Pointer = shared_ptr<Expr>;

class Visitor {
    public:
    virtual ~Visitor() = default;
    
    virtual Object visitBinaryExpr(Binary& expr) = 0;
    virtual Object visitGroupingExpr(Grouping& expr) = 0;
    virtual Object visitLiteralExpr(Literal& expr) = 0;
    virtual Object visitUnaryExpr(Unary& expr) = 0; 
};

class Expr {
    public:
    virtual ~Expr() = default;
    virtual Object accept(Visitor& visitor) = 0;
};

class Binary : public Expr {
    public:
    Pointer left;
    Token op;
    Pointer right;
    
    Binary (Pointer left, Token op, Pointer right);
    Object accept(Visitor& visitor) override;
};

class Grouping : public Expr {
    public:

    Pointer expression;
    Grouping (Pointer expression);
    Object accept (Visitor& visitor) override;
};

class Literal : public Expr {
    public:
    Object value;
    Literal (Object value);
    Object accept (Visitor& visitor) override;
};

class Unary : public Expr {
    public:
    Token op;
    Pointer right;
    Unary (Token op, Pointer right);
    Object accept (Visitor& visitor) override;
};
