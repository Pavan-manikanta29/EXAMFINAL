#ifndef MISSING_SENSOR_EXCEPTION_H
#define MISSING_SENSOR_EXCEPTION_H

#include <stdexcept>
#include <string>

class MissingSensorException : public std::runtime_error {
public:
	explicit MissingSensorException(const std::string &message);
};

#endif // MISSING_SENSOR_EXCEPTION_H


