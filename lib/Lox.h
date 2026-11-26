#pragma once
#include "TokenType.h"
#include <iostream>
#include <string>
#include "Token.h"
using namespace std;

class Lox {
    public:
    inline static bool hadError = false;
    
    Lox();
    void runFile(string path);
    void runPrompt();
    void run(string source);
    static void error(int line, string message);
    static void report (int line, string where, string message);
    static void error (Token token, string message);
        
};
     
extern Lox lox;