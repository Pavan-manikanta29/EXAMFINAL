#ifndef FACTORY_MONITOR_H
#define FACTORY_MONITOR_H

#include <vector>
#include <memory>
#include <string>
#include "Machine.h"
#include "CriticalHealthException.h"

class FactoryMonitor {
private:
	std::vector<std::shared_ptr<Machine>> machines;

public:
	FactoryMonitor() = default;
	void addMachine(const std::shared_ptr<Machine> &machine);
	const std::vector<std::shared_ptr<Machine>> &getMachines() const;
	void evaluateMachines() const;
};

#endif // FACTORY_MONITOR_H


