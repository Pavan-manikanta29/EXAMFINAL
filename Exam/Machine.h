#ifndef MACHINE_H
#define MACHINE_H

#include <string>
#include <map>
#include <memory>
#include "Sensor.h"
#include "MissingSensorException.h"

class Machine {
private:
	std::string name;
	std::map<SensorType, std::shared_ptr<Sensor>> typeToSensor;

public:
	explicit Machine(const std::string &name);

	const std::string &getName() const;
	void addSensor(const std::shared_ptr<Sensor> &sensor);
	bool hasSensor(SensorType type) const;
	std::shared_ptr<Sensor> getSensor(SensorType type) const;
	double computeHealth() const;
};

#endif // MACHINE_H


