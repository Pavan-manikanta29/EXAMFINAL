#include "FactoryMonitor.h"
#include <iostream>

void FactoryMonitor::addMachine(const std::shared_ptr<Machine> &machine) {
	if (machine) machines.emplace_back(machine);
}

const std::vector<std::shared_ptr<Machine>> &FactoryMonitor::getMachines() const {
	return machines;
}

void FactoryMonitor::evaluateMachines() const {
	for (const auto &m : machines) {
		if (!m) continue;
		double health = 0.0;
		try {
			health = m->computeHealth();
			if (health < 50.0) {
				throw CriticalHealthException("Machine '" + m->getName() + "' health critical: " + std::to_string(health));
			}
		} catch (const CriticalHealthException &ex) {
			std::cerr << "Critical Machine Failure Risk" << std::endl;
			std::cerr << ex.what() << std::endl;
		}
		std::cout << "Machine '" << m->getName() << "' Health: " << health << std::endl;
	}
}


