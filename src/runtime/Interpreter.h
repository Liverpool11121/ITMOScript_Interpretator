#ifndef INTERPRETATOR_H
#define INTERPRETATOR_H

#include <iostream>
#include <memory>
#include <stack>

#include "Value.h"
#include "ast/AST.h"

class Interpreter : public ASTVisitor {
private:
    std::shared_ptr<Environment> globs_;
    std::shared_ptr<Environment> currEnv_;
    std::istream& in_;
    std::ostream& out_;
    Value lastVal_;
    std::stack<std::string> callStack_;

    void setupBuiltins();
    void exeBlock(const std::vector<std::unique_ptr<Statement>>& stats, std::shared_ptr<Environment> envir);
    Value callFunc(const Value& function, const std::vector<Value>& args);

    Value builtinPrint(const std::vector<Value>& args);
    Value builtinPrintln(const std::vector<Value>& args);
    Value builtinRead(const std::vector<Value>& args);
    Value builtinLen(const std::vector<Value>& args);
    Value builtinAbs(const std::vector<Value>& args);
    Value builtinCeil(const std::vector<Value>& args);
    Value builtinFloor(const std::vector<Value>& args);
    Value builtinRound(const std::vector<Value>& args);
    Value builtinSqrt(const std::vector<Value>& args);
    Value builtinRnd(const std::vector<Value>& args);
    Value builtinParseNum(const std::vector<Value>& args);
    Value builtinToString(const std::vector<Value>& args);
    Value builtinLower(const std::vector<Value>& args);
    Value builtinUpper(const std::vector<Value>& args);
    Value builtinSplit(const std::vector<Value>& args);
    Value builtinJoin(const std::vector<Value>& args);
    Value builtinReplace(const std::vector<Value>& args);
    Value builtinRange(const std::vector<Value>& args);
    Value builtinPush(const std::vector<Value>& args);
    Value builtinPop(const std::vector<Value>& args);
    Value builtinInsert(const std::vector<Value>& args);
    Value builtinRemove(const std::vector<Value>& args);
    Value builtinSort(const std::vector<Value>& args);
    Value builtinStacktrace(const std::vector<Value>& args);

public:
    Interpreter(std::istream& input = std::cin, std::ostream& out_ = std::cout);
    void interpret(std::unique_ptr<Program> program);
    
    void visit(LiteralExpression& node) override;
    void visit(IdentifierExpression& node) override;
    void visit(BinaryExpression& node) override;
    void visit(UnaryExpression& node) override;
    void visit(FunctionCallExpression& node) override;
    void visit(IndexExpression& node) override;
    void visit(ListExpression& node) override;
    void visit(FunctionExpression& node) override;
    void visit(AssignmentStatement& node) override;
    void visit(BlockStatement& node) override;
    void visit(ExpressionStatement& node) override;
    void visit(IfStatement& node) override;
    void visit(WhileStatement& node) override;
    void visit(ForStatement& node) override;
    void visit(ReturnStatement& node) override;
    void visit(BreakStatement& node) override;
    void visit(ContinueStatement& node) override;
    void visit(UsingStatement& node) override;
    void visit(IndexAssignmentStatement& node) override;
    void visit(Program& node) override;
};

#endif // INTERPRETATOR_H