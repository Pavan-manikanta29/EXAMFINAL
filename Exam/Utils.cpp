#include "Utils.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>

std::string Utils::trim(const std::string &s) {
	std::size_t start = s.find_first_not_of(" \t\n\r");
	std::size_t end = s.find_last_not_of(" \t\n\r");
	if (start == std::string::npos) return "";
	return s.substr(start, end - start + 1);
}

std::string Utils::toLowerCopy(const std::string &s) {
	std::string out = s;
	std::transform(out.begin(), out.end(), out.begin(), [](unsigned char ch){ return static_cast<char>(std::tolower(ch)); });
	return out;
}

bool Utils::splitCsvSimple(const std::string &line, std::vector<std::string> &fields, std::size_t expectedFields) {
	fields.clear();
	std::string current;
	for (char ch : line) {
		if (ch == ',') {
			fields.push_back(trim(current));
			current.clear();
		} else {
			current.push_back(ch);
		}
	}
	fields.push_back(trim(current));
	if (expectedFields != 0 && fields.size() != expectedFields) return false;
	return true;
}

bool Utils::parseDouble(const std::string &s, double &out) {
	char *endPtr = nullptr;
	const char *cstr = s.c_str();
	double val = std::strtod(cstr, &endPtr);
	if (endPtr == cstr || *endPtr != '\0') return false;
	out = val;
	return true;
}


