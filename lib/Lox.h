#pragma once
#include "TokenType.h"
#include <iostream>
#include <string>
#include "Token.h"
#include "Interpreter.h"
using namespace std;

class Lox {
    inline static Interpreter interpreter;
    public:
    inline static bool hadError = false;
    inline static bool hadRuntimeError = false;
    
    Lox();
    void runFile(string path);
    void runPrompt();
    void run(string source);
    static void error(int line, string message);
    static void report (int line, string where, string message);
    static void error (Token token, string message);
    static void runtimeError(RuntimeError error);
        
};
     
extern Lox lox;