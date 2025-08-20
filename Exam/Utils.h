#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

namespace Utils {
	std::string trim(const std::string &s);
	std::string toLowerCopy(const std::string &s);
	bool splitCsvSimple(const std::string &line, std::vector<std::string> &fields, std::size_t expectedFields);
	bool parseDouble(const std::string &s, double &out);
}

#endif // UTILS_H


