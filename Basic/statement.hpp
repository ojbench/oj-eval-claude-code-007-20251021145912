/*
 * File: statement.h
 * -----------------
 * This file defines the Statement abstract type.  In
 * the finished version, this file will also specify subclasses
 * for each of the statement types.  As you design your own
 * version of this class, you should pay careful attention to
 * the exp.h interface, which is an excellent model for
 * the Statement class hierarchy.
 */

#ifndef _statement_h
#define _statement_h

#include <string>
#include <sstream>
#include "evalstate.hpp"
#include "exp.hpp"
#include "Utils/tokenScanner.hpp"
#include "program.hpp"
#include "parser.hpp"
#include "Utils/error.hpp"
#include "Utils/strlib.hpp"

class Program;

/*
 * Class: Statement
 * ----------------
 * This class is used to represent a statement in a program.
 * The model for this class is Expression in the exp.h interface.
 * Like Expression, Statement is an abstract class with subclasses
 * for each of the statement and command types required for the
 * BASIC interpreter.
 */

class Statement {

public:

/*
 * Constructor: Statement
 * ----------------------
 * The base class constructor is empty.  Each subclass must provide
 * its own constructor.
 */

    Statement();

/*
 * Destructor: ~Statement
 * Usage: delete stmt;
 * -------------------
 * The destructor deallocates the storage for this expression.
 * It must be declared virtual to ensure that the correct subclass
 * destructor is called when deleting a statement.
 */

    virtual ~Statement();

/*
 * Method: execute
 * Usage: stmt->execute(state);
 * ----------------------------
 * This method executes a BASIC statement.  Each of the subclasses
 * defines its own execute method that implements the necessary
 * operations.  As was true for the expression evaluator, this
 * method takes an EvalState object for looking up variables or
 * controlling the operation of the interpreter.
 */

    virtual void execute(EvalState &state, Program &program) = 0;

};


/*
 * Subclass: RemStatement
 * ----------------------
 * Represents a REM statement (comment).
 */
class RemStatement : public Statement {
public:
    RemStatement(std::string comment);
    virtual ~RemStatement();
    virtual void execute(EvalState &state, Program &program) override;
private:
    std::string comment;
};

/*
 * Subclass: LetStatement
 * ----------------------
 * Represents a LET statement (variable assignment).
 */
class LetStatement : public Statement {
public:
    LetStatement(std::string var, Expression *exp);
    virtual ~LetStatement();
    virtual void execute(EvalState &state, Program &program) override;
private:
    std::string var;
    Expression *exp;
};

/*
 * Subclass: PrintStatement
 * ------------------------
 * Represents a PRINT statement.
 */
class PrintStatement : public Statement {
public:
    PrintStatement(Expression *exp);
    virtual ~PrintStatement();
    virtual void execute(EvalState &state, Program &program) override;
private:
    Expression *exp;
};

/*
 * Subclass: InputStatement
 * ------------------------
 * Represents an INPUT statement.
 */
class InputStatement : public Statement {
public:
    InputStatement(std::string var);
    virtual ~InputStatement();
    virtual void execute(EvalState &state, Program &program) override;
private:
    std::string var;
};

/*
 * Subclass: EndStatement
 * ---------------------
 * Represents an END statement.
 */
class EndStatement : public Statement {
public:
    EndStatement();
    virtual ~EndStatement();
    virtual void execute(EvalState &state, Program &program) override;
};

/*
 * Subclass: GotoStatement
 * ----------------------
 * Represents a GOTO statement.
 */
class GotoStatement : public Statement {
public:
    GotoStatement(int lineNumber);
    virtual ~GotoStatement();
    virtual void execute(EvalState &state, Program &program) override;
    int getLineNumber() { return lineNumber; }
private:
    int lineNumber;
};

/*
 * Subclass: IfStatement
 * ---------------------
 * Represents an IF-THEN statement.
 */
class IfStatement : public Statement {
public:
    IfStatement(Expression *exp1, std::string op, Expression *exp2, int lineNumber);
    virtual ~IfStatement();
    virtual void execute(EvalState &state, Program &program) override;
    int getLineNumber() { return lineNumber; }
private:
    Expression *exp1, *exp2;
    std::string op;
    int lineNumber;
};

/*
 * Subclass: RunStatement
 * ----------------------
 * Represents a RUN command.
 */
class RunStatement : public Statement {
public:
    RunStatement();
    virtual ~RunStatement();
    virtual void execute(EvalState &state, Program &program) override;
};

/*
 * Subclass: ListStatement
 * -----------------------
 * Represents a LIST command.
 */
class ListStatement : public Statement {
public:
    ListStatement();
    virtual ~ListStatement();
    virtual void execute(EvalState &state, Program &program) override;
};

/*
 * Subclass: ClearStatement
 * ------------------------
 * Represents a CLEAR command.
 */
class ClearStatement : public Statement {
public:
    ClearStatement();
    virtual ~ClearStatement();
    virtual void execute(EvalState &state, Program &program) override;
};

/*
 * Subclass: QuitStatement
 * -----------------------
 * Represents a QUIT command.
 */
class QuitStatement : public Statement {
public:
    QuitStatement();
    virtual ~QuitStatement();
    virtual void execute(EvalState &state, Program &program) override;
};

#endif
