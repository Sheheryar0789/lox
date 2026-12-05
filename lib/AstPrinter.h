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
    Object visitBinaryExpr(Binary& expr) override;
    Object visitGroupingExpr(Grouping& expr) override;
    Object visitLiteralExpr(Literal& expr) override;
    Object visitUnaryExpr(Unary& expr) override;
};