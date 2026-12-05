#include "Expression.h"
#include <utility>

//binary definitions
Binary::Binary (Pointer left, Token op, Pointer right) : left(move(left)),  
op(move(op)), right(move(right)) {}

Object Binary::accept(Visitor& visitor) {
    return visitor.visitBinaryExpr(*this);
}

//grouping definitions
Grouping::Grouping (Pointer expression) : expression (move (expression)) {}

Object Grouping::accept (Visitor& visitor) {
    return visitor.visitGroupingExpr(*this);
}

//literal definitions
Literal::Literal (Object value) : value(move(value)) {}

Object Literal::accept (Visitor& visitor) {
    return visitor.visitLiteralExpr(*this);
}

//unary definitions
Unary::Unary (Token op, Pointer right) : op(move(op)), right(move(right)) {}

Object Unary::accept (Visitor& visitor) {
    return visitor.visitUnaryExpr(*this);
}
