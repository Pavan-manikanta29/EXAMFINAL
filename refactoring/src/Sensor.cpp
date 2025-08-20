#include "Sensor.h"

#include <stdexcept>

namespace {
	// Basic, sane ranges for sensor values used for validation
	constexpr double MIN_VALUE = 0.0;
}

Sensor::Sensor(Type type, double value) : type_(type), value_(value) {
	validate(type_, value_);
}

Sensor::Type Sensor::getType() const noexcept { return type_; }

double Sensor::getValue() const noexcept { return value_; }

std::string Sensor::toString(Type type) {
	switch (type) {
		case Type::Temperature: return "Temperature";
		case Type::Pressure: return "Pressure";
		case Type::Vibration: return "Vibration";
	}
	return "Unknown";
}

void Sensor::validate(Type type, double value) {
	(void)type; // currently only non-negative validation for all types
	if (value < MIN_VALUE) {
		throw std::invalid_argument("Sensor value cannot be negative");
	}
}


