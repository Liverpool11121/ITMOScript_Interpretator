#include "Parser.h"

#include <stdexcept>
#include <iostream>


void Parser::advance() {
    nowToken_ = lexer_.getToken();
}

Parser::Parser(LexicalAnalyzer& lexer)
    : lexer_(lexer)
{
    advance();
}

std::unique_ptr<Program> Parser::parse() {
    std::vector<std::unique_ptr<Statement>> stats;

    while (nowToken_.type != LexicalAnalyzer::unknown) {
        try {
            auto st = parseStat();
            if (st) {
                stats.push_back(std::move(st));
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Parse error: " << e.what() << " at line " << nowToken_.line << std::endl;
            throw;
        }
    }

    return std::make_unique<Program>(std::move(stats));
}


bool Parser::hasMatch(const std::string& val) {
    if (nowToken_.val == val) {
        advance();
        return true;
    }
    return false;
}

bool Parser::checkVal(const std::string& val) {
    return nowToken_.val == val;
}

void Parser::checkExp(const std::string& expected, const std::string& message) {
    if (nowToken_.val == expected) {
        advance();
    }
    else {
        throw std::runtime_error(message + " Expected '" + expected + "', got '" + nowToken_.val + "'");
    }
}

std::unique_ptr<Statement> Parser::parseStat() {
    if (nowToken_.val.substr(0, 2) == "//") {
        advance();
        return parseStat();
    }
    if (hasMatch("if")) {
        return parseIfStat();
    }
    if (hasMatch("while")) {
        return parseWhileStat();
    }
    if (hasMatch("for")) {
        return parseForStat();
    }
    if (hasMatch("return")) {
        return parseReturnStat();
    }
    if (hasMatch("break")) {
        return std::make_unique<BreakStatement>();
    }
    if (hasMatch("continue")) {
        return std::make_unique<ContinueStatement>();
    }
    if (hasMatch("using")) {
        return parseUsingStat();
    }

    if (nowToken_.type == LexicalAnalyzer::TokenType::id) {
        Token saved = nowToken_;
        advance();

        if (nowToken_.val == "[") {
            return parseIndexAssignmentStat(saved.val);
        }

        else if (nowToken_.val == "=" || nowToken_.val == "+=" ||
            nowToken_.val == "-=" || nowToken_.val == "*=" ||
            nowToken_.val == "/=" || nowToken_.val == "%=" ||
            nowToken_.val == "^=") {
            std::string op = nowToken_.val;
            advance();
            auto val = parseExpr();
            return std::make_unique<AssignmentStatement>(saved.val, op, std::move(val));
        }
        else {
            lexer_.getPrevToken();
            nowToken_ = saved;
        }
    }

    auto expr = parseExpr();
    return std::make_unique<ExpressionStatement>(std::move(expr));
}

std::unique_ptr<IndexAssignmentStatement> Parser::parseIndexAssignmentStat(const std::string& identifier) {
    auto object = std::make_unique<IdentifierExpression>(identifier);

    checkExp("[", "Expected '[' in index assignment");

    auto index = parseExpr();

    checkExp("]", "Expected ']' in index assignment");

    if (!checkVal("=") && !checkVal("+=") && !checkVal("-=") &&
        !checkVal("*=") && !checkVal("/=") && !checkVal("%=") && !checkVal("^=")) {
        throw std::runtime_error("Expected assignment operator in index assignment");
    }

    std::string oper = nowToken_.val;
    advance();

    auto value = parseExpr();

    return std::make_unique<IndexAssignmentStatement>(
        std::move(object),
        std::move(index),
        oper,
        std::move(value)
    );
}

std::unique_ptr<IfStatement> Parser::parseIfStat() {
    auto cond = parseExpr();
    checkExp("then", "Expected 'then' after if condition");

    std::vector<std::unique_ptr<Statement>> thenStat;
    while (!checkVal("else") && !checkVal("end") && nowToken_.type != LexicalAnalyzer::unknown) {
        thenStat.push_back(parseStat());
    }
    auto thenBr = std::make_unique<BlockStatement>(std::move(thenStat));

    std::unique_ptr<Statement> elseBr = nullptr;

    while (hasMatch("else")) {
        if (hasMatch("if")) {
            auto elseIfStmt = parseIfStat();

            return std::make_unique<IfStatement>(std::move(cond), std::move(thenBr), std::move(elseIfStmt));
        }
        else {
            std::vector<std::unique_ptr<Statement>> elseStat;
            while (!checkVal("end") && nowToken_.type != LexicalAnalyzer::unknown) {
                elseStat.push_back(parseStat());
            }
            elseBr = std::make_unique<BlockStatement>(std::move(elseStat));
            break;
        }
    }

    checkExp("end", "Expected 'end' after if statement");
    checkExp("if", "Expected 'if' after 'end'");

    return std::make_unique<IfStatement>(std::move(cond), std::move(thenBr), std::move(elseBr));
}

std::unique_ptr<WhileStatement> Parser::parseWhileStat() {
    auto condition = parseExpr();

    std::vector<std::unique_ptr<Statement>> bodyStat;
    while (!checkVal("end") && nowToken_.type != LexicalAnalyzer::unknown) {
        bodyStat.push_back(parseStat());
    }
    auto statPtr = std::make_unique<BlockStatement>(std::move(bodyStat));

    checkExp("end", "Expected 'end' after while body");
    checkExp("while", "Expected 'while' after 'end'");

    return std::make_unique<WhileStatement>(std::move(condition), std::move(statPtr));
}

std::unique_ptr<ForStatement> Parser::parseForStat() {
    if (nowToken_.type != LexicalAnalyzer::id) {
        throw std::runtime_error("Expected identifier in for loop");
    }
    std::string variable = nowToken_.val;
    advance();

    checkExp("in", "Expected 'in' in for loop");
    auto iterable = parseExpr();

    std::vector<std::unique_ptr<Statement>> bodyStat;
    while (!checkVal("end") && nowToken_.type != LexicalAnalyzer::unknown) {
        bodyStat.push_back(parseStat());
    }
    auto statPtr = std::make_unique<BlockStatement>(std::move(bodyStat));

    checkExp("end", "Expected 'end' after for body");
    checkExp("for", "Expected 'for' after 'end'");

    return std::make_unique<ForStatement>(variable, std::move(iterable), std::move(statPtr));
}

std::unique_ptr<ReturnStatement> Parser::parseReturnStat() {
    std::unique_ptr<Expression> val = nullptr;

    if (nowToken_.type != LexicalAnalyzer::unknown &&
        nowToken_.val != "end" &&
        nowToken_.val != "else")
    {
        val = parseExpr();
    }

    return std::make_unique<ReturnStatement>(std::move(val));
}

std::unique_ptr<UsingStatement> Parser::parseUsingStat() {
    if (nowToken_.type != LexicalAnalyzer::id) {
        throw std::runtime_error("Expected library name after 'using'");
    }
    std::string libName = nowToken_.val;
    advance();
    return std::make_unique<UsingStatement>(libName);
}

std::unique_ptr<Expression> Parser::parseExpr() {
    return parseLogicalOr();
}

std::unique_ptr<Expression> Parser::parseLogicalOr() {
    auto left = parseLogicalAnd();

    while (hasMatch("or")) {
        std::string op = "or";
        auto right = parseLogicalAnd();
        left = std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseLogicalAnd() {
    auto left = parseEqual();

    while (hasMatch("and")) {
        std::string op = "and";
        auto right = parseEqual();
        left = std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseEqual() {
    auto left = parseComp();

    while (nowToken_.val == "==" || nowToken_.val == "!=") {
        std::string op = nowToken_.val;
        advance();
        auto right = parseComp();
        left = std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseComp() {
    auto left = parseAdd();

    while (nowToken_.val == "<" || nowToken_.val == "<=" ||
        nowToken_.val == ">" || nowToken_.val == ">=")
    {
        std::string op = nowToken_.val;
        advance();
        auto right = parseAdd();
        left = std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseAdd() {
    auto left = parseMult();

    while (nowToken_.val == "+" || nowToken_.val == "-") {
        std::string op = nowToken_.val;
        advance();
        auto right = parseMult();
        left = std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseMult() {
    auto left = parsePow();

    while (nowToken_.val == "*" || nowToken_.val == "/" || nowToken_.val == "%") {
        std::string op = nowToken_.val;
        advance();
        auto right = parsePow();
        left = std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parsePow() {
    auto left = parseUnary();

    if (nowToken_.val == "^") {
        std::string op = nowToken_.val;
        advance();
        auto right = parsePow();
        return std::make_unique<BinaryExpression>(std::move(left), op, std::move(right));
    }

    return left;
}

std::unique_ptr<Expression> Parser::parseUnary() {
    if (nowToken_.val == "-" || nowToken_.val == "+" || nowToken_.val == "not") {
        std::string op = nowToken_.val;
        advance();
        auto expr = parseUnary();
        return std::make_unique<UnaryExpression>(op, std::move(expr));
    }

    return parsePostfix();
}

std::unique_ptr<Expression> Parser::parsePostfix() {
    auto expr = parsePrimary();

    while (true) {
        if (nowToken_.val == "(") {
            advance();
            std::vector<std::unique_ptr<Expression>> args;

            if (!checkVal(")")) {
                args.push_back(parseExpr());
                while (hasMatch(",")) {
                    args.push_back(parseExpr());
                }
            }

            checkExp(")", "Expected ')' after function arguments");
            expr = std::make_unique<FunctionCallExpression>(std::move(expr), std::move(args));
        }
        else if (nowToken_.val == "[") {
            advance();

            std::unique_ptr<Expression> ind = nullptr;
            std::unique_ptr<Expression> endInd = nullptr;

            if (!checkVal(":") && !checkVal("]")) {
                ind = parseExpr();
            }

            if (hasMatch(":")) {
                if (!checkVal("]")) {
                    endInd = parseExpr();
                }
            }

            checkExp("]", "Expected ']' after index");
            expr = std::make_unique<IndexExpression>(std::move(expr), std::move(ind), std::move(endInd));
        }
        else {
            break;
        }
    }

    return expr;
}

std::unique_ptr<Expression> Parser::parsePrimary() {
    if (nowToken_.type == LexicalAnalyzer::literal) {
        std::string val = nowToken_.val;
        advance();

        auto literalType = lexer_.isLiteral(val);
        if (literalType == LexicalAnalyzer::real) {
            return std::make_unique<LiteralExpression>(std::stod(val));
        }
        else if (literalType == LexicalAnalyzer::logical) {
            return std::make_unique<LiteralExpression>(val == "true");
        }
        else if (literalType == LexicalAnalyzer::string) {
            std::string str = val.substr(1, val.length() - 2);
            str = processEscapeSequences(str);
            return std::make_unique<LiteralExpression>(str);
        }
        else if (literalType == LexicalAnalyzer::nil) {
            return std::make_unique<LiteralExpression>(nullptr);
        }
    }

    if (nowToken_.type == LexicalAnalyzer::id) {
        std::string name = nowToken_.val;
        advance();
        return std::make_unique<IdentifierExpression>(name);
    }

    if (hasMatch("(")) {
        auto expr = parseExpr();
        checkExp(")", "Expected ')' after expression");
        return expr;
    }

    if (hasMatch("[")) {
        std::vector<std::unique_ptr<Expression>> listExp;

        if (!checkVal("]")) {
            listExp.push_back(parseExpr());
            while (hasMatch(",")) {
                listExp.push_back(parseExpr());
            }
        }

        checkExp("]", "Expected ']' after list elements");
        return std::make_unique<ListExpression>(std::move(listExp));
    }

    if (hasMatch("function")) {
        checkExp("(", "Expected '(' after 'function'");

        std::vector<std::string> params;
        if (!checkVal(")")) {
            if (nowToken_.type != LexicalAnalyzer::id) {
                throw std::runtime_error("Expected parameter name");
            }
            params.push_back(nowToken_.val);
            advance();

            while (hasMatch(",")) {
                if (nowToken_.type != LexicalAnalyzer::id) {
                    throw std::runtime_error("Expected parameter name");
                }
                params.push_back(nowToken_.val);
                advance();
            }
        }

        checkExp(")", "Expected ')' after parameters");

        std::vector<std::unique_ptr<Statement>> bodyStat;
        while (!checkVal("end") && nowToken_.type != LexicalAnalyzer::unknown) {
            bodyStat.push_back(parseStat());
        }
        auto statPtr = std::make_unique<BlockStatement>(std::move(bodyStat));

        checkExp("end", "Expected 'end' after function body");
        checkExp("function", "Expected 'function' after 'end'");

        return std::make_unique<FunctionExpression>(std::move(params), std::move(statPtr));
    }

    throw std::runtime_error("Unexpected token: " + nowToken_.val);
}

std::string Parser::processEscapeSequences(const std::string& str) {
    std::string result;
    for (size_t i = 0; i < str.length(); ++i) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            switch (str[i + 1]) {
            case 'n': 
                result += '\n'; break;
            case 't':
                result += '\t'; break;
            case 'r':
                result += '\r'; break;
            case '\\':
                result += '\\'; break;
            case '"':
                result += '"'; break;
            default:
                result += str[i + 1]; break;
            }
            i++;
        }
        else {
            result += str[i];
        }
    }
    return result;
}