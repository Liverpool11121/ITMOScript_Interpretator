#include <iostream>

#include "LexicalAnalyzer.h"

std::set<std::string> LexicalAnalyzer::getServiceWords_() {
	return {
		"function", "if", "else", "then", "for", "while", "in", "end",
		"using", "return", "break", "continue", "and", "not", "or"
	};
}

bool LexicalAnalyzer::isService_(const std::string& s) {
	static auto serviceWords = getServiceWords_();
	return serviceWords.find(s) != serviceWords.end();
}

bool LexicalAnalyzer::isIdentifier_(const std::string& s) {
	if (s.empty()) return false;
	if (!std::isalpha(s[0]) && s[0] != '_') return false;
	for (size_t i = 1; i < s.length(); i++) {
		if (!std::isalnum(s[i]) && s[i] != '_') return false;
	}
	return true;
}

bool LexicalAnalyzer::isOperation_(const std::string& s) {
	return s == "[" || s == "]" || s == "+" || s == "-" ||
		s == "*" || s == "/" || s == "%" || s == "^" ||
		s == ">" || s == ">=" || s == "<" || s == "<=" ||
		s == "==" || s == "!=" || s == "=" || s == "+=" ||
		s == "-=" || s == "*=" || s == "/=" || s == "%=" ||
		s == "^=" || s == ":" || s == "not";
}

bool LexicalAnalyzer::isPunctuation_(const std::string& s) {
	return s == ":" || s == ";" || s == "{" || s == "}";
}

bool LexicalAnalyzer::isCommand_(const std::string& s) {
	return s == ",";
}

bool LexicalAnalyzer::isBrace_(const std::string& s) {
	return s == "(" || s == ")";
}

bool LexicalAnalyzer::isComment_(const std::string& s) {
	return s.length() >= 2 && s[0] == '/' && s[1] == '/';
}

bool LexicalAnalyzer::isNumber_(const std::string& s) {
	if (s.empty()) return false;

	static const std::regex numRegex(R"(^[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?$)");
	return std::regex_match(s, numRegex);
}

bool LexicalAnalyzer::isString_(const std::string& s) {
	return s.length() >= 2 && s[0] == '"' && s.back() == '"';
}

LexicalAnalyzer::TokenType LexicalAnalyzer::getTokenType_(const std::string& s) {
	if (isComment_(s))
		return TokenType::comment;
	if (isService_(s))
		return TokenType::service;
	if (isLiteral(s) != LiteralType::none)
		return TokenType::literal;
	if (isIdentifier_(s))
		return TokenType::id;
	if (isOperation_(s))
		return TokenType::operation;
	if (isPunctuation_(s))
		return TokenType::punctuation;
	if (isCommand_(s))
		return TokenType::comma;
	if (isBrace_(s))
		return TokenType::brace;

	return TokenType::unknown;
}

void LexicalAnalyzer::addToken_(const std::string& s) {
	if (s.empty()) return;

	auto type = getTokenType_(s);
	if (type == TokenType::unknown) {
		std::cerr << "Unknown token \"" << s << "\" on line " << line_ << std::endl;
		isOk_ = false;
		exit(1);
	}

	tokens_.push_back(Token(type, s, line_));
}

bool LexicalAnalyzer::isOperatorChar_(char c) {
	return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^' ||
		c == '=' || c == '!' || c == '<' || c == '>' || c == '[' || c == ']' ||
		c == ':';
}

std::string LexicalAnalyzer::readString_(const std::string& content, size_t& pos) {
	std::string result;
	result += content[pos++];

	while (pos < content.length()) {
		char c = content[pos];
		result += c;

		if (c == '"' && (result.length() == 1 || result[result.length() - 2] != '\\')) {
			pos++;
			break;
		}
		pos++;
	}

	return result;
}

std::string LexicalAnalyzer::readNumber_(const std::string& content, size_t& pos) {
	std::string result;

	while (pos < content.length()) {
		char c = content[pos];

		if (std::isdigit(c) || c == '.' || c == '+' || c == '-' || c == 'e' || c == 'E') {
			result += c;
			pos++;

			if ((c == 'e' || c == 'E') && pos < content.length() &&
				(content[pos] == '+' || content[pos] == '-')) {
				result += content[pos];
				pos++;
			}
		}
		else {
			break;
		}
	}

	if (!isNumber_(result)) {
		size_t lastValidPos = 1;
		for (size_t i = 1; i <= result.length(); i++) {
			if (isNumber_(result.substr(0, i))) {
				lastValidPos = i;
			}
		}
		pos -= (result.length() - lastValidPos);
		result = result.substr(0, lastValidPos);
	}

	return result;
}

std::string LexicalAnalyzer::readIdentifier_(const std::string& content, size_t& pos) {
	std::string result;

	while (pos < content.length()) {
		char c = content[pos];
		if (std::isalnum(c) || c == '_') {
			result += c;
			pos++;
		}
		else {
			break;
		}
	}

	return result;
}

std::string LexicalAnalyzer::readOperator_(const std::string& content, size_t& pos) {
	std::string result;
	result += content[pos++];

	if (pos < content.length()) {
		std::string twoChar = result + content[pos];
		if (isOperation_(twoChar)) {
			result = twoChar;
			pos++;
		}
	}

	return result;
}

void LexicalAnalyzer::tokenize_(const std::string& content) {
	size_t pos = 0;

	while (pos < content.length()) {
		char c = content[pos];

		if (c == '\n') {
			line_++;
			pos++;
			continue;
		}

		if (std::isspace(c)) {
			pos++;
			continue;
		}

		if (c == '/' && pos + 1 < content.length() && content[pos + 1] == '/') {
			while (pos < content.length() && content[pos] != '\n') {
				pos++;
			}
			continue;
		}

		if (c == '"') {
			std::string str = readString_(content, pos);
			addToken_(str);
			continue;
		}

		if (std::isdigit(c) || (c == '.' && pos + 1 < content.length() && std::isdigit(content[pos + 1]))) {
			std::string num = readNumber_(content, pos);
			addToken_(num);
			continue;
		}

		if (std::isalpha(c) || c == '_') {
			std::string id = readIdentifier_(content, pos);
			addToken_(id);
			continue;
		}

		if (isOperatorChar_(c)) {
			std::string op = readOperator_(content, pos);
			addToken_(op);
			continue;
		}

		if (c == '(' || c == ')' || c == ',' || c == ';' || c == '{' || c == '}') {
			addToken_(std::string(1, c));
			pos++;
			continue;
		}

		std::cerr << "Unexpected character '" << c << "' on line " << line_ << std::endl;
		isOk_ = false;
	}
}

Token LexicalAnalyzer::getToken() {
	if (curr_ >= tokens_.size())
		return Token(unknown, "", -1);

	return tokens_[curr_++];
}

Token LexicalAnalyzer::getPrevToken() {
	if (curr_ <= 1) {
		return tokens_[0];
	}

	curr_--;
	return tokens_[curr_ - 1];
}

bool LexicalAnalyzer::getOk() const {
	return isOk_;
}

LexicalAnalyzer::LiteralType LexicalAnalyzer::isLiteral(const std::string& s) {
	if (s == "true" || s == "false")
		return LiteralType::logical;

	if (s == "nil")
		return LiteralType::nil;

	if (isString_(s))
		return LiteralType::string;

	if (isNumber_(s))
		return LiteralType::real;

	return LiteralType::none;
}

std::vector<Token> LexicalAnalyzer::getTokens() {
	return tokens_;
}

LexicalAnalyzer::LexicalAnalyzer(std::istream& path, LibParser& libParser) {
	std::string content((std::istreambuf_iterator<char>(path)), std::istreambuf_iterator<char>());

	tokenize_(content);

	for (size_t i = 0; i < tokens_.size(); i++) {
		if (tokens_[i].val == "using") {
			std::string libName;
			int startLine = tokens_[i].line;
			for (i++; i < tokens_.size() && tokens_[i].line == startLine && tokens_[i].val != ";"; i++) {
				libName += tokens_[i].val;
			}
			if (i >= tokens_.size() || tokens_[i].val != ";") {
				throw std::runtime_error("Expected ';' after 'using'");
			}
			if (libParser.addLib(libName)) {
				std::string libPath = libParser.getPath(libName);
				if (!libPath.empty()) {

					std::ifstream libFile(libPath);
					if (!libFile.is_open()) {
						throw std::runtime_error("Could not open library file: " + libPath);
					}
					std::string s;
					std::stringstream libContent;
					libContent << libFile.rdbuf();
					libFile.close();

					LexicalAnalyzer libLexer(libContent, libParser);
					auto libTokens = libLexer.getTokens();
					tokens_.insert(tokens_.begin() + i + 1, libTokens.begin(), libTokens.end());
					i += libTokens.size();
				}
			}
		}
	}
}

Token::Token(LexicalAnalyzer::TokenType tp, const std::string& val, int ln)
	: type(tp)
	, val(val)
	, line(ln)
{
}

Token::Token()
	: type(LexicalAnalyzer::TokenType::unknown)
	, val("")
	, line(-1)
{
}