#include "Machine.h"

#include <algorithm>

Machine::Machine(const std::vector<Sensor>& sensors) : sensors_(sensors) {}

void Machine::addSensor(const Sensor& sensor) {
	sensors_.push_back(sensor);
}

double Machine::computeHealth(const HealthWeights& weights) const {
	const double temperature = getSensorValueOrDefault(Sensor::Type::Temperature, 0.0);
	const double pressure = getSensorValueOrDefault(Sensor::Type::Pressure, 0.0);
	const double vibration = getSensorValueOrDefault(Sensor::Type::Vibration, 0.0);

	const double deduction = temperature * weights.temperatureFactor +
		pressure * weights.pressureFactor +
		vibration * weights.vibrationFactor;

	return 100.0 - deduction;
}

bool Machine::hasAlert(const HealthWeights& weights, double alertThreshold) const {
	return computeHealth(weights) < alertThreshold;
}

const std::vector<Sensor>& Machine::getSensors() const noexcept {
	return sensors_;
}

double Machine::getSensorValueOrDefault(Sensor::Type type, double defaultValue) const {
	for (const Sensor& s : sensors_) {
		if (s.getType() == type) {
			return s.getValue();
		}
	}
	return defaultValue;
}


