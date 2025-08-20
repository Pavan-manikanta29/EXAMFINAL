#include "Sensor.h"
#include "SensorType.h"

void Sensor::validateReading(SensorType t, double r) {
	if (r < 0) {
		throw InvalidSensorException("Negative reading for sensor type '" + SensorTypeUtils::toString(t) + "'");
	}
	switch (t) {
		case SensorType::Temperature:
			if (r > 1000) throw InvalidSensorException("Unrealistic temperature reading: " + std::to_string(r));
			break;
		case SensorType::Pressure:
			if (r > 10000) throw InvalidSensorException("Unrealistic pressure reading: " + std::to_string(r));
			break;
		case SensorType::Vibration:
			if (r > 10) throw InvalidSensorException("Unrealistic vibration reading: " + std::to_string(r));
			break;
	}
}

Sensor::Sensor(const std::string &id, SensorType type, double reading)
	: id(id), type(type), reading(reading) {
	validateReading(type, reading);
}

const std::string &Sensor::getId() const { return id; }
SensorType Sensor::getType() const { return type; }
double Sensor::getReading() const { return reading; }


