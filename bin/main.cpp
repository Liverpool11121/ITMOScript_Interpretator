#include <iostream>
#include <fstream>
#include <cstring>
#include <memory>

#include "interpreter.h"

#include "AST.h"
#include "Parser.h"
#include "LibParser.h"
#include "interpretator.h"
#include "LexicalAnalyzer.h"

bool endsWithIs(const std::string& str) {
    const std::string suf = ".is";
    if (str.size() < suf.size()) {
		return false;
	}
    return str.rfind(suf) == str.size() - suf.size();
}

std::istream& GetIn(const std::string& in) {
    static std::ifstream file;
    if (endsWithIs(in)) {
        file.open(in);
        return file;
    }
    return std::cin;
}
std::ostream& GetOut(const std::string& out) {
    static std::ofstream file;
    if (endsWithIs(out)) {
        file.open(out);
        return file;
    }
    return std::cout;
}


int main(int argc, char* argv[]) {
	if (argc > 5) {
		std::cerr << "Wrong number of arguments\n";
	}
	std::string in = "-1";
	std::string out = "-1"; 
	for (int i = 1; i < argc; i++) {
		if (!std::strcmp(argv[i], "-i") || !std::strcmp(argv[i], "--input")) {
			i++;
			if (i >= argc) {
				std::cerr << "Wrong --input parameters\n";
				return 0;
			}
			in = argv[i];
		}
		else if (!std::strcmp(argv[i], "-o") || !std::strcmp(argv[i], "--output")) {
			i++;
			if (i >= argc) {
				std::cerr << "Wrong --output parameters\n";
				return 0;
			}
			out = argv[i];
		}
		else {
			std::cerr << "Unknown parameter\n";
			return 0;
		}
	}
	std::ifstream input(in);
	std::ofstream output(out);
	if(!interpret(GetIn(in), GetOut(out))) {
		return 1;
	}
	return 0;
}