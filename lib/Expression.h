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
    
    virtual any visitBinaryExpr(Binary& expr) = 0;
    virtual any visitGroupingExpr(Grouping& expr) = 0;
    virtual any visitLiteralExpr(Literal& expr) = 0;
    virtual any visitUnaryExpr(Unary& expr) = 0; 
};

class Expr {
    public:
    virtual ~Expr() = default;
    virtual any accept(Visitor& visitor) = 0;
};

class Binary : public Expr {
    public:
    Pointer left;
    Token op;
    Pointer right;
    
    Binary (Pointer left, Token op, Pointer right);
    any accept(Visitor& visitor) override;
};

class Grouping : public Expr {
    public:

    Pointer expression;
    Grouping (Pointer expression);
    any accept (Visitor& visitor) override;
};

class Literal : public Expr {
    public:
    Object value;
    Literal (Object value);
    any accept (Visitor& visitor) override;
};

class Unary : public Expr {
    public:
    Token op;
    Pointer right;
    Unary (Token op, Pointer right);
    any accept (Visitor& visitor) override;
};
