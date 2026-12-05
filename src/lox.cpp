#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "Scanner.h"
#include "Lox.h"
#include "Parser.h"
#include "Expression.h"
#include "Parser.h"
#include "AstPrinter.h"

using namespace std;
    
Lox::Lox() {}
void Lox::runFile(string path) {
    ifstream file(path); 
    string content = "";
    
    if (!file.is_open()){
        cerr << "Failed to open file: " << path << endl;
        return;
    } 

    string line;
    while (getline(file, line)) {
        content = content + line;
    }
    file.close();
    
    run(content);
    if (hadError) exit(65);
    if (hadRuntimeError) exit(70);
    return;
}

void Lox::runPrompt() {
    string input;
    for (;;) {
        cout << "> ";
        getline(cin, input);
        if (input == "exit") break;
        run(input);
        hadError = false;
    }
}

void Lox::run(string source) {
    // initialize scanner class obj and list of Token (another object)
    Scanner scanner(source);
    // AstPrinter printer;
    vector<Token> tokens = scanner.scanTokens();
    Parser parser(tokens);
    Pointer expression = parser.parse();
    if (hadError) return;
    
    /*
    // for (Token token : tokens) {
    //         cout << token.toString() << endl;
    // } it was for debugging
    */

    /*
    //for parsing test
    // string output = printer.print(expression);
    // cout<< output<< endl;
    */
    
    interpreter.interpret(expression);
}

void Lox::error(int line, string message) {
    report(line, "", message);
}

void Lox::report (int line, string where, string message){
    cerr << "[line " << line << "] Error " << where << ":" << message << endl;
    hadError = true;
}

void Lox::error(Token token, string message) {
    if (token.type == TokenType::END_OF_FILE) {
        report(token.line, " at end", message);
    } else {
        report(token.line, " at '" + token.lexeme + "'", message);
    }
}

void Lox::runtimeError(RuntimeError error) {
    string msg = error.what();
    cout<< msg + "\n[line " + to_string(error.token.line) + "]" << endl;
    hadRuntimeError = true;
}

        
    
Lox lox;