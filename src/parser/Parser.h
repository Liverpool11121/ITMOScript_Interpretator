#pragma once
#include <memory>

#include "ast/AST.h"
#include "lexer/LexicalAnalyzer.h"

class Parser {
public:
    Parser(LexicalAnalyzer& lexer);
    std::unique_ptr<Program> parse();

private:
    LexicalAnalyzer& lexer_;
    Token nowToken_;

    void advance();
    bool hasMatch(const std::string& val);
    bool checkVal(const std::string& val);
    void checkExp(const std::string& expected, const std::string& info);

    std::unique_ptr<Statement> parseStat();
    std::unique_ptr<IfStatement> parseIfStat();
    std::unique_ptr<WhileStatement> parseWhileStat();
    std::unique_ptr<ForStatement> parseForStat();
    std::unique_ptr<ReturnStatement> parseReturnStat();
    std::unique_ptr<UsingStatement> parseUsingStat();

    std::unique_ptr<Expression> parseExpr();
    std::unique_ptr<Expression> parseLogicalOr();
    std::unique_ptr<Expression> parseLogicalAnd();
    std::unique_ptr<Expression> parseEqual();
    std::unique_ptr<Expression> parseComp();
    std::unique_ptr<Expression> parseAdd();
    std::unique_ptr<Expression> parseMult();
    std::unique_ptr<Expression> parsePow();
    std::unique_ptr<Expression> parseUnary();
    std::unique_ptr<Expression> parsePostfix();
    std::unique_ptr<Expression> parsePrimary();

    std::string processEscapeSequences(const std::string& str);

    std::unique_ptr<IndexAssignmentStatement> parseIndexAssignmentStat(const std::string& identifier);
};