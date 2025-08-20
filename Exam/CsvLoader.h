#ifndef CSV_LOADER_H
#define CSV_LOADER_H

#include <string>
#include <map>
#include <memory>

class FactoryMonitor;
class Machine;

namespace CsvLoader {
	// Loads machines and sensors from CSV into monitor and machines map.
	// Returns number of non-empty lines read. Throws on file open error or when file has no non-empty lines.
	std::size_t load(const std::string &filePath, FactoryMonitor &monitor, std::map<std::string, std::shared_ptr<Machine>> &machines);
}

#endif // CSV_LOADER_H


