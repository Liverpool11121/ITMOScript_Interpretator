#pragma once
#include <memory>
#include <vector>
#include <string>
#include <variant>

class ASTVisitor;
class ASTNode;

class Expression;
class LiteralExpression;
class IdentifierExpression;
class BinaryExpression;
class UnaryExpression;
class FunctionCallExpression;
class IndexExpression;
class ListExpression;
class FunctionExpression;

class Statement;
class AssignmentStatement;
class BlockStatement;
class ExpressionStatement;
class IfStatement;
class WhileStatement;
class ForStatement;
class ReturnStatement;
class BreakStatement;
class ContinueStatement;
class UsingStatement;
class IndexAssignmentStatement;

class Program;

using LiteralValue = std::variant<double, std::string, bool, std::nullptr_t>;

class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;
    virtual void visit(LiteralExpression& node) = 0;
    virtual void visit(IdentifierExpression& node) = 0;
    virtual void visit(BinaryExpression& node) = 0;
    virtual void visit(UnaryExpression& node) = 0;
    virtual void visit(FunctionCallExpression& node) = 0;
    virtual void visit(IndexExpression& node) = 0;
    virtual void visit(ListExpression& node) = 0;
    virtual void visit(FunctionExpression& node) = 0;
    virtual void visit(AssignmentStatement& node) = 0;
    virtual void visit(BlockStatement& node) = 0;
    virtual void visit(ExpressionStatement& node) = 0;
    virtual void visit(IfStatement& node) = 0;
    virtual void visit(WhileStatement& node) = 0;
    virtual void visit(ForStatement& node) = 0;
    virtual void visit(ReturnStatement& node) = 0;
    virtual void visit(BreakStatement& node) = 0;
    virtual void visit(ContinueStatement& node) = 0;
    virtual void visit(UsingStatement& node) = 0;
    virtual void visit(IndexAssignmentStatement& node) = 0;
    virtual void visit(Program& node) = 0;
};

class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void accept(ASTVisitor& visitor) = 0;
};

class Expression : public ASTNode {};

class Statement : public ASTNode {};

class LiteralExpression : public Expression {
public:
    LiteralValue val;

    LiteralExpression(LiteralValue value) : val(value) {}
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class IdentifierExpression : public Expression {
public:
    std::string name;

    IdentifierExpression(const std::string& n)
        : name(n)
    {}

    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class BinaryExpression : public Expression {
public:
    std::string oper;

    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;

    BinaryExpression(std::unique_ptr<Expression> lhs, const std::string& op, std::unique_ptr<Expression> rhs)
        : left(std::move(lhs))
        , oper(op)
        , right(std::move(rhs))
    {
    }

    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class UnaryExpression : public Expression {
public:
    std::string oper;
    std::unique_ptr<Expression> expres;

    UnaryExpression(const std::string& op, std::unique_ptr<Expression> expr)
        : oper(op), expres(std::move(expr)) {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class FunctionCallExpression : public Expression {
public:
    std::unique_ptr<Expression> func;
    std::vector<std::unique_ptr<Expression>> args;

    FunctionCallExpression(std::unique_ptr<Expression> ffunc, std::vector<std::unique_ptr<Expression>> argss)
        : func(std::move(ffunc)), args(std::move(argss)) {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class IndexExpression : public Expression {
public:
    std::unique_ptr<Expression> exprPtr;

    std::unique_ptr<Expression> ind;
    std::unique_ptr<Expression> endInd;

    IndexExpression(std::unique_ptr<Expression> exp, std::unique_ptr<Expression> in, std::unique_ptr<Expression> final = nullptr)
        : exprPtr(std::move(exp)), ind(std::move(in)), endInd(std::move(final)) {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class ListExpression : public Expression {
public:
    std::vector<std::unique_ptr<Expression>> listExp;

    ListExpression(std::vector<std::unique_ptr<Expression>> datas)
        : listExp(std::move(datas)) {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class FunctionExpression : public Expression {
public:
    std::vector<std::string> params;
    std::shared_ptr<Statement> statPtr;

    FunctionExpression(std::vector<std::string> params, std::unique_ptr<Statement> stat)
        : params(std::move(params))
        , statPtr(std::move(stat))
    {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};


class AssignmentStatement : public Statement {
public:
    std::string id;
    std::string oper;

    std::unique_ptr<Expression> val;

    AssignmentStatement(const std::string& iid, const std::string& op, std::unique_ptr<Expression> value)
        : id(iid)
        , oper(op)
        , val(std::move(value))
    {
    }

    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class BlockStatement : public Statement {
public:
    std::vector<std::unique_ptr<Statement>> stats;

    BlockStatement(std::vector<std::unique_ptr<Statement>> sts)
        : stats(std::move(sts)) {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class ExpressionStatement : public Statement {
public:
    std::unique_ptr<Expression> expr;

    ExpressionStatement(std::unique_ptr<Expression> eexpr)
        : expr(std::move(eexpr)) {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class IfStatement : public Statement {
public:
    std::unique_ptr<Expression> cond;
    std::unique_ptr<Statement> thenBr;
    std::unique_ptr<Statement> elseBr;

    IfStatement(std::unique_ptr<Expression> ccond, std::unique_ptr<Statement> tthen, std::unique_ptr<Statement> els = nullptr)
        : cond(std::move(ccond))
        , thenBr(std::move(tthen))
        , elseBr(std::move(els))
    {
    }

    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class WhileStatement : public Statement {
public:
    std::unique_ptr<Expression> cond;
    std::unique_ptr<Statement> stat;

    WhileStatement(std::unique_ptr<Expression> ccond, std::unique_ptr<Statement> statm)
        : cond(std::move(ccond))
        , stat(std::move(statm))
    {
    }

    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class ForStatement : public Statement {
public:
    std::string variate;
    std::unique_ptr<Expression> iter;
    std::unique_ptr<Statement> stat;

    ForStatement(const std::string& var, std::unique_ptr<Expression> it, std::unique_ptr<Statement> statm)
        : variate(var)
        , iter(std::move(it))
        , stat(std::move(statm))
    {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class ReturnStatement : public Statement {
public:
    std::unique_ptr<Expression> val;

    ReturnStatement(std::unique_ptr<Expression> value = nullptr)
        : val(std::move(value)) {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class BreakStatement : public Statement {
public:
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class ContinueStatement : public Statement {
public:
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class UsingStatement : public Statement {
public:
    std::string libName;

    UsingStatement(const std::string& lib)
        : libName(lib)
    {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class IndexAssignmentStatement : public Statement {
public:
    std::unique_ptr<Expression> object;
    std::unique_ptr<Expression> index;
    std::string oper;
    std::unique_ptr<Expression> value;

    IndexAssignmentStatement(std::unique_ptr<Expression> obj,
        std::unique_ptr<Expression> idx,
        const std::string& op,
        std::unique_ptr<Expression> val)
        : object(std::move(obj)), index(std::move(idx)), oper(op), value(std::move(val)) {
    }

    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

class Program : public ASTNode {
public:
    std::vector<std::unique_ptr<Statement>> stats;

    Program(std::vector<std::unique_ptr<Statement>> sts)
        : stats(std::move(sts)) {
    }
    void accept(ASTVisitor& visitor) override {
        visitor.visit(*this);
    }
};

