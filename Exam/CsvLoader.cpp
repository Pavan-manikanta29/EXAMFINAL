#include "CsvLoader.h"
#include "FactoryMonitor.h"
#include "Machine.h"
#include "Sensor.h"
#include "SensorType.h"
#include "Utils.h"
#include "InvalidSensorException.h"

#include <fstream>
#include <iostream>
#include <vector>
#include <stdexcept>

std::size_t CsvLoader::load(const std::string &filePath, FactoryMonitor &monitor, std::map<std::string, std::shared_ptr<Machine>> &machines) {
	std::ifstream file(filePath);
	if (!file.is_open()) {
		throw std::runtime_error("Failed to open CSV file: " + filePath);
	}

	std::string line;
	int lineNumber = 0;
	std::size_t nonEmptyLines = 0;
	std::vector<std::string> fields;

	while (std::getline(file, line)) {
		lineNumber++;
		if (Utils::trim(line).empty()) continue;
		nonEmptyLines++;
		try {
			if (!Utils::splitCsvSimple(line, fields, 3)) {
				throw std::runtime_error("CSV parse error (expect 3 fields) on line " + std::to_string(lineNumber));
			}

			const std::string &machineName = fields[0];
			const std::string &typeStr = fields[1];
			const std::string &readingStr = fields[2];

			if (machineName.empty() || typeStr.empty() || readingStr.empty()) {
				throw std::runtime_error("CSV validation error (empty field) on line " + std::to_string(lineNumber));
			}

			double reading = 0.0;
			if (!Utils::parseDouble(readingStr, reading)) {
				throw std::runtime_error("CSV validation error (non-numeric reading) on line " + std::to_string(lineNumber) + ": '" + readingStr + "'");
			}

			if (machines.find(machineName) == machines.end()) {
				machines[machineName] = std::make_shared<Machine>(machineName);
				monitor.addMachine(machines[machineName]);
			}

			try {
				SensorType st = SensorTypeUtils::parse(typeStr);
				auto sensor = std::make_shared<Sensor>(machineName + ":" + SensorTypeUtils::toString(st), st, reading);
				machines[machineName]->addSensor(sensor);
			} catch (const InvalidSensorException &ex) {
				std::cerr << "Invalid sensor on line " << lineNumber << ": " << ex.what() << std::endl;
			}
		} catch (const std::exception &ex) {
			std::cerr << "Row error: " << ex.what() << " | Content: '" << line << "'" << std::endl;
		}
	}

	file.close();
	if (nonEmptyLines == 0) {
		throw std::runtime_error("CSV file is empty: " + filePath);
	}
	return nonEmptyLines;
}


