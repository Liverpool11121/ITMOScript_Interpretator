#pragma once
#include <iostream>
#include <memory>
#include <sstream>
#include <set>

#include "ast/AST.h"

class ASTPrinter : public ASTVisitor {
private:
    int h_ = 0;
    std::ostringstream out_;

    void printIndent() {
        for (int i = 0; i < h_; i++) {
            out_ << "  ";
        }
    }

    std::string litToString(const LiteralValue& val) {
        return std::visit([](const auto& v) -> std::string {
            using T = std::decay_t<decltype(v)>;
            if constexpr (std::is_same_v<T, double>) {
                return std::to_string(v);
            }
            else if constexpr (std::is_same_v<T, std::string>) {
                return "\"" + v + "\"";
            }
            else if constexpr (std::is_same_v<T, bool>) {
                return v ? "true" : "false";
            }
            else if constexpr (std::is_same_v<T, std::nullptr_t>) {
                return "nil";
            }
            return "unknown";
            }, val);
    }

public:
    std::string print(ASTNode& node) {
        out_.str("");
        out_.clear();
        h_ = 0;
        node.accept(*this);
        return out_.str();
    }

    void visit(LiteralExpression& node) override {
        printIndent();
        out_ << "LiteralExpression: " << litToString(node.val) << "\n";
    }

    void visit(IdentifierExpression& node) override {
        printIndent();
        out_ << "IdentifierExpression: " << node.name << "\n";
    }

    void visit(BinaryExpression& node) override {
        printIndent();
        out_ << "BinaryExpression: " << node.oper << "\n";
        h_++;
        if (node.left) {
            printIndent();
            out_ << "Left:\n";
            h_++;
            node.left->accept(*this);
            h_--;
        }
        if (node.right) {
            printIndent();
            out_ << "Right:\n";
            h_++;
            node.right->accept(*this);
            h_--;
        }
        h_--;
    }

    void visit(UnaryExpression& node) override {
        printIndent();
        out_ << "UnaryExpression: " << node.oper << "\n";
        if (node.expres) {
            h_++;
            node.expres->accept(*this);
            h_--;
        }
    }

    void visit(FunctionCallExpression& node) override {
        printIndent();
        out_ << "FunctionCallExpression:\n";
        h_++;
        if (node.func) {
            printIndent();
            out_ << "Function:\n";
            h_++;
            node.func->accept(*this);
            h_--;
        }
        if (!node.args.empty()) {
            printIndent();
            out_ << "Arguments (" << node.args.size() << "):\n";
            h_++;
            for (const auto& arg : node.args) {
                if (arg)
                    arg->accept(*this);
            }
            h_--;
        }
        h_--;
    }

    void visit(IndexExpression& node) override {
        printIndent();
        out_ << "IndexExpression:\n";
        h_++;
        if (node.exprPtr) {
            printIndent();
            out_ << "Object:\n";
            h_++;
            node.exprPtr->accept(*this);
            h_--;
        }
        if (node.ind) {
            printIndent();
            out_ << "Index:\n";
            h_++;
            node.ind->accept(*this);
            h_--;
        }
        if (node.endInd) {
            printIndent();
            out_ << "EndIndex:\n";
            h_++;
            node.endInd->accept(*this);
            h_--;
        }
        h_--;
    }

    void visit(ListExpression& node) override {
        printIndent();
        out_ << "ListExpression (" << node.listExp.size() << " elements):\n";
        h_++;
        for (const auto& elem : node.listExp) {
            if (elem) elem->accept(*this);
        }
        h_--;
    }

    void visit(FunctionExpression& node) override {
        printIndent();
        out_ << "FunctionExpression:\n";
        h_++;
        printIndent();
        out_ << "Parameters: [";
        for (size_t i = 0; i < node.params.size(); i++) {
            if (i > 0) out_ << ", ";
            out_ << node.params[i];
        }
        out_ << "]\n";
        if (node.statPtr) {
            printIndent();
            out_ << "Body:\n";
            h_++;
            node.statPtr->accept(*this);
            h_--;
        }
        h_--;
    }

    void visit(AssignmentStatement& node) override {
        printIndent();
        out_ << "AssignmentStatement: " << node.id << " " << node.oper << "\n";
        if (node.val) {
            h_++;
            node.val->accept(*this);
            h_--;
        }
    }

    void visit(BlockStatement& node) override {
        printIndent();
        out_ << "BlockStatement (" << node.stats.size() << " statements):\n";
        h_++;
        for (const auto& stmt : node.stats) {
            if (stmt) stmt->accept(*this);
        }
        h_--;
    }

    void visit(ExpressionStatement& node) override {
        printIndent();
        out_ << "ExpressionStatement:\n";
        if (node.expr) {
            h_++;
            node.expr->accept(*this);
            h_--;
        }
    }

    void visit(IfStatement& node) override {
        printIndent();
        out_ << "IfStatement:\n";
        h_++;
        if (node.cond) {
            printIndent();
            out_ << "Condition:\n";
            h_++;
            node.cond->accept(*this);
            h_--;
        }
        if (node.thenBr) {
            printIndent();
            out_ << "Then:\n";
            h_++;
            node.thenBr->accept(*this);
            h_--;
        }
        if (node.elseBr) {
            printIndent();
            out_ << "Else:\n";
            h_++;
            node.elseBr->accept(*this);
            h_--;
        }
        h_--;
    }

    void visit(WhileStatement& node) override {
        printIndent();
        out_ << "WhileStatement:\n";
        h_++;
        if (node.cond) {
            printIndent();
            out_ << "Condition:\n";
            h_++;
            node.cond->accept(*this);
            h_--;
        }
        if (node.stat) {
            printIndent();
            out_ << "Body:\n";
            h_++;
            node.stat->accept(*this);
            h_--;
        }
        h_--;
    }

    void visit(ForStatement& node) override {
        printIndent();
        out_ << "ForStatement: " << node.variate << "\n";
        h_++;
        if (node.iter) {
            printIndent();
            out_ << "Iterable:\n";
            h_++;
            node.iter->accept(*this);
            h_--;
        }
        if (node.stat) {
            printIndent();
            out_ << "Body:\n";
            h_++;
            node.stat->accept(*this);
            h_--;
        }
        h_--;
    }

    void visit(ReturnStatement& node) override {
        printIndent();
        out_ << "ReturnStatement:\n";
        if (node.val) {
            h_++;
            node.val->accept(*this);
            h_--;
        }
    }

    void visit(BreakStatement& node) override {
        printIndent();
        out_ << "BreakStatement\n";
    }

    void visit(ContinueStatement& node) override {
        printIndent();
        out_ << "ContinueStatement\n";
    }

    void visit(UsingStatement& node) override {
        printIndent();
        out_ << "UsingStatement: " << node.libName << "\n";
    }

    void visit(IndexAssignmentStatement& node) override {};

    void visit(Program& node) override {
        out_ << "Program (" << node.stats.size() << " statements):\n";
        h_++;
        for (const auto& stmt : node.stats) {
            if (stmt) stmt->accept(*this);
        }
        h_--;
    }
};

class ASTValidator : public ASTVisitor {
private:
    std::vector<std::string> errs;
    std::vector<std::string> wars;

    void addError(const std::string& message) {
        errs.push_back("ERROR: " + message);
    }

    void addWarning(const std::string& message) {
        wars.push_back("WARNING: " + message);
    }

    bool isValidIdentifier(const std::string& name) {
        if (name.empty()) return false;

        if (!std::isalpha(name[0]) && name[0] != '_') {
            return false;
        }

        for (size_t i = 1; i < name.size(); i++) {
            if (!std::isalnum(name[i]) && name[i] != '_') {
                return false;
            }
        }

        return true;
    }

public:
    struct ValidationResult {
        std::vector<std::string> errs;
        std::vector<std::string> wars;
        bool isValid() const { return errs.empty(); }
    };

    ValidationResult validate(ASTNode& node) {
        errs.clear();
        wars.clear();
        node.accept(*this);
        return { errs, wars };
    }

    void visit(LiteralExpression& node) override {}

    void visit(IdentifierExpression& node) override {
        if (node.name.empty()) {
            addError("Identifier name is empty");
        }
        else if (!isValidIdentifier(node.name)) {
            addWarning("Identifier '" + node.name + "' has unusual format");
        }
    }

    void visit(BinaryExpression& node) override {
        if (!node.left) {
            addError("Binary expression missing left operand");
        }
        else {
            node.left->accept(*this);
        }

        if (!node.right) {
            addError("Binary expression missing right operand");
        }
        else {
            node.right->accept(*this);
        }

        if (node.oper.empty()) {
            addError("Binary expression missing operator");
        }
    }

    void visit(UnaryExpression& node) override {
        if (!node.expres) {
            addError("Unary expression missing operand");
        }
        else {
            node.expres->accept(*this);
        }

        if (node.oper.empty()) {
            addError("Unary expression missing operator");
        }
    }

    void visit(FunctionCallExpression& node) override {
        if (!node.func) {
            addError("Function call missing function expression");
        }
        else {
            node.func->accept(*this);
        }

        for (const auto& arg : node.args) {
            if (!arg) {
                addError("Function call has null argument");
            }
            else {
                arg->accept(*this);
            }
        }
    }

    void visit(IndexExpression& node) override {
        if (!node.exprPtr) {
            addError("Index expression missing object");
        }
        else {
            node.exprPtr->accept(*this);
        }

        if (!node.ind) {
            addError("Index expression missing index");
        }
        else {
            node.ind->accept(*this);
        }

        if (node.endInd) {
            node.endInd->accept(*this);
        }
    }

    void visit(ListExpression& node) override {
        for (const auto& elem : node.listExp) {
            if (!elem) {
                addError("List expression has null element");
            }
            else {
                elem->accept(*this);
            }
        }
    }

    void visit(FunctionExpression& node) override {
        if (!node.statPtr) {
            addError("Function expression missing body");
        }
        else {
            node.statPtr->accept(*this);
        }

        std::set<std::string> paramSet;
        for (const auto& param : node.params) {
            if (param.empty()) {
                addError("Function parameter name is empty");
            }
            else if (!isValidIdentifier(param)) {
                addWarning("Function parameter '" + param + "' has unusual format");
            }
            else if (paramSet.count(param)) {
                addError("Duplicate parameter name: " + param);
            }
            else {
                paramSet.insert(param);
            }
        }

        if (node.params.size() > 10) {
            addWarning("Function has many parameters (" + std::to_string(node.params.size()) + ") - consider refactoring");
        }
    }

    void visit(AssignmentStatement& node) override {
        if (node.id.empty()) {
            addError("Assignment statement has empty identifier");
        }

        if (node.oper.empty()) {
            addError("Assignment statement missing operator");
        }

        if (!node.val) {
            addError("Assignment statement missing value");
        }
        else {
            node.val->accept(*this);
        }
    }

    void visit(BlockStatement& node) override {
        for (const auto& stmt : node.stats) {
            if (!stmt) {
                addError("Block statement has null statement");
            }
            else {
                stmt->accept(*this);
            }
        }
    }

    void visit(ExpressionStatement& node) override {
        if (!node.expr) {
            addError("Expression statement missing expression");
        }
        else {
            node.expr->accept(*this);
        }
    }

    void visit(IfStatement& node) override {
        if (!node.cond) {
            addError("If statement missing condition");
        }
        else {
            node.cond->accept(*this);
        }

        if (!node.thenBr) {
            addError("If statement missing then branch");
        }
        else {
            node.thenBr->accept(*this);
        }

        if (node.elseBr) {
            node.elseBr->accept(*this);
        }
    }

    void visit(WhileStatement& node) override {
        if (!node.cond) {
            addError("While statement missing condition");
        }
        else {
            node.cond->accept(*this);
        }

        if (!node.stat) {
            addError("While statement missing body");
        }
        else {
            node.stat->accept(*this);
        }
    }


    void visit(ForStatement& node) override {
        if (node.variate.empty()) {
            addError("For statement missing variable name");
        }

        if (!node.iter) {
            addError("For statement missing iterable");
        }
        else {
            node.iter->accept(*this);
        }

        if (!node.stat) {
            addError("For statement missing body");
        }
        else {
            node.stat->accept(*this);
        }
    }

    void visit(ReturnStatement& node) override {
        if (node.val) {
            node.val->accept(*this);
        }
    }

    void visit(IndexAssignmentStatement& node) override {};

    void visit(BreakStatement& node) override {}

    void visit(ContinueStatement& node) override {}

    void visit(UsingStatement& node) override {
        if (node.libName.empty()) {
            addError("Using statement missing library name");
        }
    }

    void visit(Program& node) override {
        for (const auto& stmt : node.stats) {
            if (!stmt) {
                addError("Program has null statement");
            }
            else {
                stmt->accept(*this);
            }
        }
    }
};

void testAST(std::unique_ptr<ASTNode> ast) {
    if (!ast) {
        std::cout << "ERROR: AST is null!\n";
        return;
    }

    ASTPrinter printer;
    ASTValidator valid;

    std::cout << "AST Structure\n";
    std::cout << printer.print(*ast) << "\n";

    std::cout << "Validation Results\n";
    auto res = valid.validate(*ast);

    if (res.isValid()) {
        std::cout << "AST structure is valid!\n";
    }
    else {
        std::cout << "Found " << res.errs.size() << " error(s):\n";
        for (const auto& error : res.errs) {
            std::cout << "  " << error << "\n";
        }
    }

    if (!res.wars.empty()) {
        std::cout << "Found " << res.wars.size() << " warning(s):\n";
        for (const auto& warning : res.wars) {
            std::cout << "  " << warning << "\n";
        }
    }
}