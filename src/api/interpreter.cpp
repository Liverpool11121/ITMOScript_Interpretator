#include <algorithm>
#include <exception>
#include <iosfwd>
#include <iostream>
#include <ostream>

#include "itmoscript/interpreter.h"

#include "lexer/LexicalAnalyzer.h"
#include "modules/LibParser.h"
#include "parser/Parser.h"
#include "runtime/Interpreter.h"

bool interpret(std::istream& input, std::ostream& output) {
    try {
        LibParser libParser("");
    	LexicalAnalyzer lexer(input, libParser);
    	if (!lexer.getOk()) {
        	std::cerr << "Lexer said that you loose in this battle. But you can fix code and win this war!" << std::endl;
        	return true;
    	}
    
    	Parser parser(lexer);
    	auto ast = parser.parse();
    	Interpreter i(input, output);
    	i.interpret(std::move(ast));
	}
	catch (const std::exception& e) {
    	std::cerr << "Error: " << e.what() << std::endl;
    	return false;
	}	
    catch (...) {
        output << "Unknown error occurred" << std::endl;
        return false;
    }
    return true;
}
