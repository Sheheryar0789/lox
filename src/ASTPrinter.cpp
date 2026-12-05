#include "AstPrinter.h"


string AstPrinter::print(Pointer expr) {
    return get<string>(expr->accept(*this));
}

Object AstPrinter::visitBinaryExpr(Binary& expr) {
    string leftStr = get<string>(expr.left->accept(*this));
    string rightStr = get<string>(expr.right->accept(*this));
    return "(" + expr.op.lexeme + " " + leftStr + " " + rightStr + ")";
}

Object AstPrinter::visitGroupingExpr(Grouping& expr) {
    string inner = get<string>(expr.expression->accept(*this));
    return "(group "+ inner +")";
} 

Object AstPrinter::visitLiteralExpr(Literal& expr) {
    cout<<expr.value.index()<<endl;
    if (holds_alternative<monostate>(expr.value)) {
        return string("nil");
    }
    if (holds_alternative<string>(expr.value)) {
        return get<string>(expr.value);
    }
    if (holds_alternative<double>(expr.value)) {
        return to_string(get<double>(expr.value));  
    }
    return string(get<bool>(expr.value) ? "true" : "false");
}

Object AstPrinter::visitUnaryExpr(Unary& expr) {
    string rightStr = get<string>(expr.right->accept(*this));
    return "("+expr.op.lexeme + " " + rightStr+ ")";
}



/*showing output 
int main () {

    auto l1 = make_shared<Literal>(45.67);
    auto l2 = make_shared<Literal>(123.0);
    Token sub(TokenType::MINUS, "-", monostate{}, 1);
    
    Token mul(TokenType::STAR, "*", monostate{}, 1);
    auto u1 = make_shared<Unary>(sub, l2);
    auto g1 = make_shared<Grouping>(l1);

    Pointer expr = make_shared<Binary>(u1, mul, g1);
    AstPrinter printer;
    string output = printer.print(expr);

    cout << output << endl;
   return 0;
}

*/