#pragma once

#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <variant>
#include <map>
#include "TokenType.h"
#include "Token.h"

using namespace std;
using Object = variant<monostate, string, double, bool>;

class Scanner {
    int start = 0;
    int current = 0;
    int line = 1;
    public:
    string source;
    vector<Token> tokens; 
    // List<Token> tokens = new List<>(); original as directed : (a lo mejor nosotros no tenemos inicializar esto)
    inline static map<string, TokenType> keywords = {
        {"and", AND},
        {"class", CLASS},
        {"else", ELSE},
        {"false", FALSE},
        {"for", FOR},
        {"fun", FUN},
        {"if", IF},
        {"nil", NIL},
        {"or", OR},
        {"print", PRINT},
        {"return", RETURN},
        {"super", SUPER},
        {"this", THIS},
        {"true", TRUE},
        {"var", VAR},
        {"while", WHILE}
    };
    


    Scanner(string source);
    vector<Token> scanTokens();
    bool isAtEnd();
    void scanToken(); 
    char advance();
    void addToken(TokenType type);
    void addToken(TokenType type, Object literal);
    bool match(char expected);
    char peek();
    char peekNext();
    void String(); 
    bool isDigit(char c);
    void number();
    void identifier();
    bool isAlpha(char c);
    bool isAlphaNumeric(char c);
    int getSourceLength();
};