#pragma once
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>

class LibParser {
public:
	LibParser(const std::string& libs);

	bool addLib(const std::string& name);
	std::string parseLib(const std::string& name);
	std::string getPath(const std::string& name);

private:
	std::string libs_;
	std::unordered_set<std::string> wasUsed_;

	std::vector<std::string> split(const std::string& s, char delim);
	std::string toSrt(std::ifstream& in);
};

