#pragma once

#include <string>
#include <vector>

#include "Machine.h"

class FactoryMonitor {
public:
	FactoryMonitor() = default;

	// Loads machines from a CSV file. Supports optional header.
	// Throws std::runtime_error on IO or parsing errors.
	void loadFromCsv(const std::string& filePath);

	// Loads the original program's two machines (fallback for robustness)
	void loadDefaultSampleData();

	double calculateAverageHealth(const HealthWeights& weights) const;
	const std::vector<Machine>& getMachines() const noexcept;

private:
	static std::vector<std::string> splitCsvLine(const std::string& line);
	static std::string trim(const std::string& s);
	static bool looksLikeHeader(const std::vector<std::string>& columns);
	static double parseDouble(const std::string& token);

	std::vector<Machine> machines_;
};


