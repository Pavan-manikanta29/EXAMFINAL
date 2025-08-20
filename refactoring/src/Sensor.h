#pragma once

#include <string>

class Sensor {
public:
	// Enumerates supported sensor types
	enum class Type { Temperature, Pressure, Vibration };

	// Constructs a sensor and validates its value
	Sensor(Type type, double value);

	// Accessors
	Type getType() const noexcept;
	double getValue() const noexcept;
	static std::string toString(Type type);

private:
	static void validate(Type type, double value);

	Type type_;
	double value_;
};


