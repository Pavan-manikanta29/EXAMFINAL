#include "Machine.h"
#include <iostream>

Machine::Machine(const std::string &name) : name(name) {}

const std::string &Machine::getName() const { return name; }

void Machine::addSensor(const std::shared_ptr<Sensor> &sensor) {
	if (!sensor) return;
	typeToSensor[sensor->getType()] = sensor;
}

bool Machine::hasSensor(SensorType type) const {
	return typeToSensor.find(type) != typeToSensor.end();
}

std::shared_ptr<Sensor> Machine::getSensor(SensorType type) const {
	auto it = typeToSensor.find(type);
	if (it != typeToSensor.end()) return it->second;
	return nullptr;
}

double Machine::computeHealth() const {
	try {
		if (!hasSensor(SensorType::Temperature) || !hasSensor(SensorType::Pressure) || !hasSensor(SensorType::Vibration)) {
			throw MissingSensorException("One or more required sensors are missing for machine '" + name + "'");
		}
	} catch (const MissingSensorException &ex) {
		std::cerr << "Sensor Offline Warning" << std::endl;
	}

	double temp = 0.0;
	double pressure = 0.0;
	double vibration = 0.0;

	if (auto s = getSensor(SensorType::Temperature)) temp = s->getReading();
	if (auto s = getSensor(SensorType::Pressure)) pressure = s->getReading();
	if (auto s = getSensor(SensorType::Vibration)) vibration = s->getReading();

	double health = 100.0 - (temp / 2.0 + pressure / 10.0 + vibration * 20.0);
	if (health < 0) health = 0;
	if (health > 100) health = 100;
	return health;
}


