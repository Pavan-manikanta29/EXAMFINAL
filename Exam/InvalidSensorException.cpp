#include "InvalidSensorException.h"

InvalidSensorException::InvalidSensorException(const std::string &message)
	: std::runtime_error(message) {}


