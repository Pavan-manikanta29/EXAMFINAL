#ifndef INVALID_SENSOR_EXCEPTION_H
#define INVALID_SENSOR_EXCEPTION_H

#include <stdexcept>
#include <string>

class InvalidSensorException : public std::runtime_error {
public:
	explicit InvalidSensorException(const std::string &message);
};

#endif // INVALID_SENSOR_EXCEPTION_H


