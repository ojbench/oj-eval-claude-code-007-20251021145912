/*
 * File: Basic.cpp
 * ---------------
 * This file is the starter project for the BASIC interpreter.
 */

#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include "exp.hpp"
#include "parser.hpp"
#include "program.hpp"
#include "Utils/error.hpp"
#include "Utils/tokenScanner.hpp"
#include "Utils/strlib.hpp"


/* Function prototypes */

void processLine(std::string line, Program &program, EvalState &state);

/* Main program */

int main() {
    EvalState state;
    Program program;
    //cout << "Stub implementation of BASIC" << endl;
    while (true) {
        try {
            std::string input;
            getline(std::cin, input);
            if (input.empty())
                continue;
            processLine(input, program, state);
        } catch (ErrorException &ex) {
            std::cout << ex.getMessage() << std::endl;
        }
    }
    return 0;
}

/*
 * Function: processLine
 * Usage: processLine(line, program, state);
 * -----------------------------------------
 * Processes a single line entered by the user.  In this version of
 * implementation, the program reads a line, parses it as an expression,
 * and then prints the result.  In your implementation, you will
 * need to replace this method with one that can respond correctly
 * when the user enters a program line (which begins with a number)
 * or one of the BASIC commands, such as LIST or RUN.
 */

void processLine(std::string line, Program &program, EvalState &state) {
    TokenScanner scanner;
    scanner.ignoreWhitespace();
    scanner.scanNumbers();
    scanner.setInput(line);

    if (!scanner.hasMoreTokens()) {
        return;
    }

    std::string firstToken = scanner.nextToken();

    // Check if it's a line number
    TokenType tokenType = scanner.getTokenType(firstToken);
    if (tokenType == NUMBER) {
        int lineNumber = std::stoi(firstToken);

        if (!scanner.hasMoreTokens()) {
            // Empty line number - remove this line
            program.removeSourceLine(lineNumber);
        } else {
            // Program line
            std::string remaining = line.substr(firstToken.length());
            while (remaining[0] == ' ') remaining = remaining.substr(1);

            program.addSourceLine(lineNumber, line);

            // Parse the statement
            TokenScanner stmtScanner;
            stmtScanner.ignoreWhitespace();
            stmtScanner.scanNumbers();
            stmtScanner.setInput(remaining);

            if (!stmtScanner.hasMoreTokens()) {
                return;
            }

            std::string cmd = stmtScanner.nextToken();
            Statement *stmt = nullptr;

            if (cmd == "REM") {
                std::string comment = "";
                if (stmtScanner.hasMoreTokens()) {
                    comment = stmtScanner.nextToken();
                }
                stmt = new RemStatement(comment);
            } else if (cmd == "LET") {
                std::string var = stmtScanner.nextToken();
                if (stmtScanner.nextToken() != "=") error("Syntax error in LET");
                Expression *exp = parseExp(stmtScanner);
                stmt = new LetStatement(var, exp);
            } else if (cmd == "PRINT") {
                Expression *exp = parseExp(stmtScanner);
                stmt = new PrintStatement(exp);
            } else if (cmd == "INPUT") {
                std::string var = stmtScanner.nextToken();
                stmt = new InputStatement(var);
            } else if (cmd == "END") {
                stmt = new EndStatement();
            } else if (cmd == "GOTO") {
                int targetLine = std::stoi(stmtScanner.nextToken());
                stmt = new GotoStatement(targetLine);
            } else if (cmd == "IF") {
                // Read the condition expression by parsing up to THEN
                std::string condition = "";
                std::vector<std::string> beforeTHEN;
                while (stmtScanner.hasMoreTokens()) {
                    std::string token = stmtScanner.nextToken();
                    if (token == "THEN") break;
                    beforeTHEN.push_back(token);
                }

                if (beforeTHEN.size() < 3) error("Syntax error in IF");

                // Parse: exp1 op exp2
                Expression *exp1 = nullptr;
                std::string op;
                Expression *exp2 = nullptr;

                // Find the operator (should be at position 1 in the tokens)
                for (size_t i = 0; i < beforeTHEN.size(); i++) {
                    if (beforeTHEN[i] == "=" || beforeTHEN[i] == "<" || beforeTHEN[i] == ">") {
                        // Build left expression
                        TokenScanner leftScanner;
                        leftScanner.ignoreWhitespace();
                        leftScanner.scanNumbers();
                        std::string leftExp = "";
                        for (size_t j = 0; j < i; j++) {
                            leftExp += beforeTHEN[j];
                            if (j < i - 1) leftExp += " ";
                        }
                        leftScanner.setInput(leftExp);
                        exp1 = parseExp(leftScanner);

                        // Set operator
                        op = beforeTHEN[i];

                        // Build right expression
                        TokenScanner rightScanner;
                        rightScanner.ignoreWhitespace();
                        rightScanner.scanNumbers();
                        std::string rightExp = "";
                        for (size_t j = i + 1; j < beforeTHEN.size(); j++) {
                            rightExp += beforeTHEN[j];
                            if (j < beforeTHEN.size() - 1) rightExp += " ";
                        }
                        rightScanner.setInput(rightExp);
                        exp2 = parseExp(rightScanner);

                        break;
                    }
                }

                if (exp1 == nullptr || exp2 == nullptr || op.empty()) {
                    error("Syntax error in IF condition");
                }

                int targetLine = std::stoi(stmtScanner.nextToken());
                stmt = new IfStatement(exp1, op, exp2, targetLine);
            } else {
                error("Invalid command in program line");
            }

            if (stmt != nullptr) {
                program.setParsedStatement(lineNumber, stmt);
            }
        }
        return;
    }

    // Direct commands
    Statement *stmt = nullptr;

    if (firstToken == "RUN") {
        stmt = new RunStatement();
    } else if (firstToken == "LIST") {
        stmt = new ListStatement();
    } else if (firstToken == "CLEAR") {
        stmt = new ClearStatement();
    } else if (firstToken == "QUIT") {
        stmt = new QuitStatement();
    } else if (firstToken == "LET") {
        std::string var = scanner.nextToken();
        if (scanner.nextToken() != "=") error("Syntax error in LET");
        Expression *exp = parseExp(scanner);
        stmt = new LetStatement(var, exp);
    } else if (firstToken == "PRINT") {
        Expression *exp = parseExp(scanner);
        stmt = new PrintStatement(exp);
    } else if (firstToken == "INPUT") {
        std::string var = scanner.nextToken();
        stmt = new InputStatement(var);
    } else if (firstToken == "END") {
        stmt = new EndStatement();
    } else {
        error("Invalid command");
    }

    if (stmt != nullptr) {
        stmt->execute(state, program);
        delete stmt;
    }
}

