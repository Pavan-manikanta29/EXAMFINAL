#pragma once

#include <vector>

#include "Sensor.h"

struct HealthWeights {
	double temperatureFactor;
	double pressureFactor;
	double vibrationFactor;
};

class Machine {
public:
	Machine() = default;
	explicit Machine(const std::vector<Sensor>& sensors);

	void addSensor(const Sensor& sensor);
	double computeHealth(const HealthWeights& weights) const;
	bool hasAlert(const HealthWeights& weights, double alertThreshold) const;

	const std::vector<Sensor>& getSensors() const noexcept;

private:
	double getSensorValueOrDefault(Sensor::Type type, double defaultValue) const;

	std::vector<Sensor> sensors_;
};


