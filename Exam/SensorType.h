#ifndef SENSOR_TYPE_H
#define SENSOR_TYPE_H

#include <string>

enum class SensorType {
	Temperature,
	Pressure,
	Vibration
};

namespace SensorTypeUtils {
	bool isValid(SensorType type);
	std::string toString(SensorType type);
	SensorType parse(const std::string &typeStr);
}

#endif // SENSOR_TYPE_H


