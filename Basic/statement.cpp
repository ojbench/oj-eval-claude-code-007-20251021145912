/*
 * File: statement.cpp
 * -------------------
 * This file implements the Statement subclasses for the BASIC interpreter.
 */

#include "statement.hpp"
#include <iostream>
#include <cstdlib>
#include <string>

/* Implementation of the Statement class */

Statement::Statement() = default;

Statement::~Statement() = default;

/* Implementation of RemStatement */
RemStatement::RemStatement(std::string comment) {
    this->comment = comment;
}

RemStatement::~RemStatement() = default;

void RemStatement::execute(EvalState &state, Program &program) {
    // REM statements do nothing
}

/* Implementation of LetStatement */
LetStatement::LetStatement(std::string var, Expression *exp) {
    this->var = var;
    this->exp = exp;
}

LetStatement::~LetStatement() {
    delete exp;
}

void LetStatement::execute(EvalState &state, Program &program) {
    int value = exp->eval(state);
    state.setValue(var, value);
}

/* Implementation of PrintStatement */
PrintStatement::PrintStatement(Expression *exp) {
    this->exp = exp;
}

PrintStatement::~PrintStatement() {
    delete exp;
}

void PrintStatement::execute(EvalState &state, Program &program) {
    int value = exp->eval(state);
    std::cout << value << std::endl;
}

/* Implementation of InputStatement */
InputStatement::InputStatement(std::string var) {
    this->var = var;
}

InputStatement::~InputStatement() = default;

void InputStatement::execute(EvalState &state, Program &program) {
    std::string input;
    std::getline(std::cin, input);
    int value = std::stoi(input);
    state.setValue(var, value);
}

/* Implementation of EndStatement */
EndStatement::EndStatement() = default;

EndStatement::~EndStatement() = default;

void EndStatement::execute(EvalState &state, Program &program) {
    std::exit(0);
}

/* Implementation of GotoStatement */
GotoStatement::GotoStatement(int lineNumber) {
    this->lineNumber = lineNumber;
}

GotoStatement::~GotoStatement() = default;

void GotoStatement::execute(EvalState &state, Program &program) {
    throw lineNumber;  // Throw line number to indicate jump
}

/* Implementation of IfStatement */
IfStatement::IfStatement(Expression *exp1, std::string op, Expression *exp2, int lineNumber) {
    this->exp1 = exp1;
    this->op = op;
    this->exp2 = exp2;
    this->lineNumber = lineNumber;
}

IfStatement::~IfStatement() {
    delete exp1;
    delete exp2;
}

void IfStatement::execute(EvalState &state, Program &program) {
    int left = exp1->eval(state);
    int right = exp2->eval(state);
    bool conditionMet = false;

    if (op == "=") conditionMet = (left == right);
    else if (op == "<") conditionMet = (left < right);
    else if (op == ">") conditionMet = (left > right);
    else error("Invalid operator in IF statement");

    if (conditionMet) {
        throw lineNumber;  // Throw line number if condition is met
    }
}

/* Implementation of RunStatement */
RunStatement::RunStatement() = default;

RunStatement::~RunStatement() = default;

void RunStatement::execute(EvalState &state, Program &program) {
    int currentLine = program.getFirstLineNumber();
    while (currentLine != -1) {
        Statement *stmt = program.getParsedStatement(currentLine);
        if (stmt == nullptr) {
            currentLine = program.getNextLineNumber(currentLine);
            continue;
        }

        try {
            stmt->execute(state, program);
            currentLine = program.getNextLineNumber(currentLine);
        } catch (int jumpToLine) {
            currentLine = jumpToLine;
        }
    }
}

/* Implementation of ListStatement */
ListStatement::ListStatement() = default;

ListStatement::~ListStatement() = default;

void ListStatement::execute(EvalState &state, Program &program) {
    int currentLine = program.getFirstLineNumber();
    while (currentLine != -1) {
        std::string line = program.getSourceLine(currentLine);
        if (!line.empty()) {
            std::cout << line << std::endl;
        }
        currentLine = program.getNextLineNumber(currentLine);
    }
}

/* Implementation of ClearStatement */
ClearStatement::ClearStatement() = default;

ClearStatement::~ClearStatement() = default;

void ClearStatement::execute(EvalState &state, Program &program) {
    program.clear();
    state.Clear();
}

/* Implementation of QuitStatement */
QuitStatement::QuitStatement() = default;

QuitStatement::~QuitStatement() = default;

void QuitStatement::execute(EvalState &state, Program &program) {
    std::exit(0);
}
