#pragma once 
#include <iostream>
#include <string>
#include <any>
#include <memory>
#include <variant>
#include "Expression.h"

class AstPrinter : public Visitor {
    public:
    string print(Pointer expr);
    any visitBinaryExpr(Binary& expr) override;
    any visitGroupingExpr(Grouping& expr) override;
    any visitLiteralExpr(Literal& expr) override;
    any visitUnaryExpr(Unary& expr) override;
};