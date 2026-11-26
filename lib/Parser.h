#pragma once
#include <vector>
#include "Lox.h"
#include "Token.h"
#include "TokenType.h"
#include "Expression.h"
#include <stdexcept> 
#include <initializer_list> // lets us mimic the tokentype... list in the parameters of match function
using namespace std;

class ParseError : public runtime_error {
    public:
    ParseError(string message = "") : runtime_error(message) {}
};

class Parser {
    vector<Token> tokens; 
    int current = 0;

    Pointer expression();

    Pointer equality();

    bool match (initializer_list<TokenType> types);

    Token consume (TokenType type, string message);

    bool check (TokenType type);

    bool isAtEnd();

    Token advance();
     
    const Token& peek();

    const Token& previous();

    ParseError error (Token token, string message);

    Pointer comparison ();
    
    Pointer term ();
    
    Pointer factor ();
    Pointer unary();
    
    Pointer primary();
    
    void synchronize();

    public:
    Parser(vector<Token> tokens) : tokens(tokens){};

    Pointer parse();
};