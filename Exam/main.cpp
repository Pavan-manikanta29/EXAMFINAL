#include <iostream>
#include <map>
#include <memory>

#include "FactoryMonitor.h"
#include "CsvLoader.h"

int main(int argc, char **argv) {
	std::string filePath = "sample.csv";
	if (argc > 1) filePath = argv[1];

	FactoryMonitor monitor;
	std::map<std::string, std::shared_ptr<Machine>> machines;

	try {
		CsvLoader::load(filePath, monitor, machines);
	} catch (const std::exception &ex) {
		std::cerr << "File processing error: " << ex.what() << std::endl;
		return 1;
	}

	try {
		monitor.evaluateMachines();
	} catch (const std::exception &ex) {
		std::cerr << "Monitoring error: " << ex.what() << std::endl;
		return 1;
	}

	return 0;
}


