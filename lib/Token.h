#pragma once
#include <iostream>
#include <string>
#include <variant>
#include "TokenType.h"
using namespace std;
using Object = variant<monostate, string, double, bool>;

class Token {
    public:
    TokenType type;
    string lexeme;
    Object literal; // was Object datatype in java
    int line; 
    
    Token(TokenType type, string lexeme, Object literal, int line);

    string toString();
    string literalToString(Object &literal);
    string tokenToString(TokenType type);
};