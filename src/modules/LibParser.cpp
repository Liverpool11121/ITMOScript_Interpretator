#include <sstream>
#include <iostream>

#include "LibParser.h"
std::vector<std::string> LibParser::split(const std::string& s, char delim) {
	std::stringstream ss(s);
	std::string item;
	std::vector<std::string> elems;
	
	while (std::getline(ss, item, delim)) {
		elems.emplace_back(item);
	}

	return elems;
}

std::string LibParser::toSrt(std::ifstream& in) {
	std::ostringstream oss;
	oss << in.rdbuf();
	return oss.str();
}

LibParser::LibParser(const std::string& libs)
	: libs_(libs)
{}

bool LibParser::addLib(const std::string& name) {
	if (wasUsed_.count(name))
		return false;
	
	wasUsed_.insert(name);
	std::string path = getPath(name);
	std::ifstream file;
	file.open(path, std::ios::in);
	if (file.is_open()) {
		file.close();
		return true;
	}
	std::cerr << "Warning: unknown library\n";
	return false;
}

std::string LibParser::parseLib(const std::string& name) {
	std::string path = getPath(name);
	std::ifstream file;
	file.open(path, std::ios::in);
	if (file.is_open()) {
		std::string res = toSrt(file);
		return res;
	}
	throw std::runtime_error(("Unknown library: " + name).c_str());
}

std::string LibParser::getPath(const std::string& name) {
	std::string path = libs_;
	if (path.empty()) {
		return "";
	}

	if (*path.rbegin() != '\\')
		path.push_back('\\');

	const auto dirs = split(name, '.');
	for (const auto & dir : dirs) {
		path += dir + "\\";
	}

	path += (*dirs.rbegin()) + ".is";

	return path;
}
