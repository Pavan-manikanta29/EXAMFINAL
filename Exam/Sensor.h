#ifndef SENSOR_H
#define SENSOR_H

#include <string>
#include "InvalidSensorException.h"
#include "SensorType.h"

class Sensor {
private:
	std::string id;
	SensorType type;
	double reading;

public:
	Sensor(const std::string &id, SensorType type, double reading);

	const std::string &getId() const;
	SensorType getType() const;
	double getReading() const;

	static void validateReading(SensorType type, double reading);
};

#endif // SENSOR_H


