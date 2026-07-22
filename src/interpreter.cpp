#include "interpreter.h"

bool interpret(std::istream& input, std::ostream& output) {
    try {
        LibParser lp("");
    	LexicalAnalyzer lexer(input, lp);
    	if (!lexer.getOk()) {
        	std::cerr << "Lexer said that you loose in this battle. But you can fix code and win this war!" << std::endl;
        	return 1;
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