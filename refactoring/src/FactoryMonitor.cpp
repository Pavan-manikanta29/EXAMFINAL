#include "FactoryMonitor.h"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

void FactoryMonitor::loadFromCsv(const std::string& filePath) {
	machines_.clear();

	std::ifstream input(filePath);
	if (!input.is_open()) {
		throw std::runtime_error("Unable to open CSV file: " + filePath);
	}

	std::string line;
	bool headerProcessed = false;
	while (std::getline(input, line)) {
		const std::string trimmed = trim(line);
		if (trimmed.empty()) {
			continue;
		}

		std::vector<std::string> cols = splitCsvLine(trimmed);
		if (cols.empty()) {
			continue;
		}

		if (!headerProcessed && looksLikeHeader(cols)) {
			headerProcessed = true;
			continue;
		}
		headerProcessed = true;

		if (cols.size() != 3) {
			throw std::runtime_error("Malformed CSV row: expected 3 columns");
		}

		double temperature = parseDouble(cols[0]);
		double pressure = parseDouble(cols[1]);
		double vibration = parseDouble(cols[2]);

		Machine m;
		m.addSensor(Sensor(Sensor::Type::Temperature, temperature));
		m.addSensor(Sensor(Sensor::Type::Pressure, pressure));
		m.addSensor(Sensor(Sensor::Type::Vibration, vibration));
		machines_.push_back(m);
	}

	if (machines_.empty()) {
		throw std::runtime_error("CSV contained no data rows");
	}
}

void FactoryMonitor::loadDefaultSampleData() {
	machines_.clear();

	Machine m0;
	m0.addSensor(Sensor(Sensor::Type::Temperature, 95));
	m0.addSensor(Sensor(Sensor::Type::Pressure, 220));
	m0.addSensor(Sensor(Sensor::Type::Vibration, 0.7));
	machines_.push_back(m0);

	Machine m1;
	m1.addSensor(Sensor(Sensor::Type::Temperature, 120));
	m1.addSensor(Sensor(Sensor::Type::Pressure, 0));
	m1.addSensor(Sensor(Sensor::Type::Vibration, 1.5));
	machines_.push_back(m1);
}

double FactoryMonitor::calculateAverageHealth(const HealthWeights& weights) const {
	if (machines_.empty()) {
		return 0.0;
	}
	double total = 0.0;
	for (const Machine& m : machines_) {
		total += m.computeHealth(weights);
	}
	return total / static_cast<double>(machines_.size());
}

const std::vector<Machine>& FactoryMonitor::getMachines() const noexcept {
	return machines_;
}

std::vector<std::string> FactoryMonitor::splitCsvLine(const std::string& line) {
	std::vector<std::string> result;
	std::string token;
	std::istringstream ss(line);
	while (std::getline(ss, token, ',')) {
		result.push_back(trim(token));
	}
	return result;
}

std::string FactoryMonitor::trim(const std::string& s) {
	std::size_t start = 0;
	while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])) != 0) {
		++start;
	}
	std::size_t end = s.size();
	while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])) != 0) {
		--end;
	}
	return s.substr(start, end - start);
}

bool FactoryMonitor::looksLikeHeader(const std::vector<std::string>& columns) {
	if (columns.size() != 3) {
		return true;
	}
	// If all three parse as numbers, it's likely data not header
	try {
		(void)parseDouble(columns[0]);
		(void)parseDouble(columns[1]);
		(void)parseDouble(columns[2]);
		return false;
	} catch (...) {
		return true;
	}
}

double FactoryMonitor::parseDouble(const std::string& token) {
	std::size_t pos = 0;
	double value = 0.0;
	try {
		value = std::stod(token, &pos);
	} catch (const std::exception&) {
		throw std::runtime_error("Invalid numeric value: '" + token + "'");
	}
	if (pos != token.size()) {
		throw std::runtime_error("Invalid numeric value (trailing characters): '" + token + "'");
	}
	return value;
}


