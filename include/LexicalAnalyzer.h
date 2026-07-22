#pragma once
#include <regex>
#include <string>
#include <set>
#include <vector>
#include <fstream>
#include <iostream>

#include "LibParser.h"

struct Token;

class LexicalAnalyzer {
public:
	enum LiteralType {
		logical,
		nil,
		none,
		real,
		string
	};
	enum TokenType {
		brace,
		comma,
		comment,
		id,
		literal,
		operation,
		punctuation,
		service,
		unknown
	};

	LexicalAnalyzer(std::istream& path, LibParser& libParser);

	bool getOk() const;
	Token getToken();
	Token getPrevToken();
	LiteralType isLiteral(const std::string& s);
	std::vector<Token> getTokens();

private:
	int line_ = 1;
	int curr_ = 0;
	bool isOk_ = true;
	std::vector<Token> tokens_;

	std::set<std::string> getServiceWords_();
	bool isService_(const std::string& s);
	bool isPunctuation_(const std::string& s);
	bool isIdentifier_(const std::string& s);
	bool isOperation_(const std::string& s);
	bool isComment_(const std::string& s);
	bool isCommand_(const std::string& s);
	bool isBrace_(const std::string& s);
	bool isNumber_(const std::string& s);
	bool isString_(const std::string& s);

	TokenType getTokenType_(const std::string& s);
	void addToken_(const std::string& s);
	void tokenize_(const std::string& content);
	bool isOperatorChar_(char c);
	std::string readString_(const std::string& content, size_t& pos);
	std::string readNumber_(const std::string& content, size_t& pos);
	std::string readIdentifier_(const std::string& content, size_t& pos);
	std::string readOperator_(const std::string& content, size_t& pos);
};

struct Token {
	LexicalAnalyzer::TokenType type;
	std::string val;
	int line;

	Token(LexicalAnalyzer::TokenType tp, const std::string& val, int ln);
	Token();
};