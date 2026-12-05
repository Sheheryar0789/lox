#include <iostream>
#include "Interpreter.h"
#include "Lox.h"

Object Interpreter::evaluate(Pointer& expr) {
    return expr->accept(*this);
}

bool Interpreter::isTruthy(Object object) {
    if(holds_alternative<monostate>(object)) return false;
    if(holds_alternative<bool>(object)) return get<bool>(object);
    return true;
}

string Interpreter::stringyfy(Object object) {
    if (holds_alternative<monostate>(object)) return "nil";

    if (holds_alternative<double>(object)) {
        string text = to_string(get<double>(object));
        if (text.ends_with(".0")) {
            text = text.substr(0, text.size() - 2);
        }
        return text;
    }

    if (holds_alternative<bool>(object)){
        if (get<bool>(object)) return "true";
        return "false";
    }

    string text = get<string>(object);
    return text;
}

void Interpreter::checkNumberOperand(Token op, Object operand) {
    if (holds_alternative<double>(operand)) return;
    // throw creates the temp instance of the class by itself and "throws" it away
    throw RuntimeError(op, "Operand must be a number.");
}

void Interpreter::checkNumberOperands(Token op, Object operand1, Object operand2) {
    if (holds_alternative<double>(operand1) && holds_alternative<double>(operand2)) return;
    // throw creates the temp instance of the class by itself and "throws" it away
    throw RuntimeError(op, "Operand must be a number.");
}

bool Interpreter::isEqual(Object a, Object b) {
    if (holds_alternative<monostate>(a) && holds_alternative<monostate>(b)) return true;
    if (holds_alternative<monostate>(a)) return false;
    return (a == b);
}

Object Interpreter::visitLiteralExpr(Literal& expr) {
    return expr.value;
}

Object Interpreter::visitGroupingExpr(Grouping& expr) {
    return evaluate(expr.expression);
}

Object Interpreter::visitUnaryExpr(Unary& expr) {
    Object right = evaluate(expr.right);
    switch (expr.op.type) {
        case BANG :
            return !isTruthy(right);
        case MINUS:
            checkNumberOperand(expr.op, right);
            return - get<double>(right);
        default: break;
    }

}


Object Interpreter::visitBinaryExpr(Binary& expr) {
    Object left = evaluate(expr.left);
    Object right = evaluate(expr.right);

    switch (expr.op.type)
    {
    case GREATER:
        checkNumberOperands(expr.op, left, right);
        return get<double>(left) > get<double>(right);
    case GREATER_EQUAL:
        checkNumberOperands(expr.op, left, right);
        return get<double>(left) >= get<double>(right);
    case LESS:
        checkNumberOperands(expr.op, left, right);
        return get<double>(left) < get<double>(right);
    case LESS_EQUAL:
        checkNumberOperands(expr.op, left, right);
        return get<double>(left) <= get<double>(right);
    case BANG_EQUAL: return !isEqual(left, right);
    case EQUAL_EQUAL: return isEqual(left, right);
    case MINUS:
        checkNumberOperands(expr.op, left, right);
        return get<double>(left) - get<double>(right);
    case PLUS:
        if (holds_alternative<double>(left) && holds_alternative<double>(right)){
            return get<double>(left) + get<double>(right); 
        }
        
        if (holds_alternative<string>(left) && holds_alternative<string>(right)){
            return get<string>(left) + get<string>(right); 
        }
            
        throw RuntimeError(expr.op, "Operands must be two numbers or two strings.");
    case STAR:
        checkNumberOperands(expr.op, left, right);
        return get<double>(left) * get<double>(right);
    case SLASH:
        checkNumberOperands(expr.op, left, right);
        return get<double>(left) / get<double>(right);
    default: break;
    }
}

void Interpreter::interpret(Pointer& expr) {
    try
    {
        Object value = evaluate(expr);

        // if(holds_alternative<string>(value)) {
        //     cout << get<string>(value) << endl;
        // } else if(holds_alternative<double>(value)) {
        //     cout << get<double>(value) << endl;
        // } else if(holds_alternative<bool>(value)) {
        //     cout << (get<bool>(value) ? "true" : "false") << endl;
        // } else if(holds_alternative<monostate>(value)) {
        //     cout << "nil" << endl;
        // }

        cout << stringyfy(value) << endl;
    }
    catch(const RuntimeError &error)
    {
        Lox::runtimeError(error);
    }
    
}

