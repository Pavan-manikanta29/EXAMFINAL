#include <iostream>
#include <string>

#include "FactoryMonitor.h"

int main(int argc, char** argv) {
	const HealthWeights weights{0.5, 0.1, 20.0};
	const double alertThreshold = 50.0;

	FactoryMonitor monitor;

	// Optional CSV path as first argument
	if (argc > 1) {
		try {
			monitor.loadFromCsv(argv[1]);
		} catch (const std::exception&) {
			// Fallback to default sample to preserve behavior
			monitor.loadDefaultSampleData();
		}
	} else {
		// If no CSV specified, attempt to read default file, else fall back
		try {
			monitor.loadFromCsv("data.csv");
		} catch (const std::exception&) {
			monitor.loadDefaultSampleData();
		}
	}

	const auto& machines = monitor.getMachines();
	for (std::size_t i = 0; i < machines.size(); ++i) {
		double health = machines[i].computeHealth(weights);
		std::cout << "Machine " << i << " health:" << health << std::endl;
		if (machines[i].hasAlert(weights, alertThreshold)) {
			std::cout << "ALERT" << std::endl;
		}
	}

	return 0;
}


