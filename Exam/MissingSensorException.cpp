#include "MissingSensorException.h"

MissingSensorException::MissingSensorException(const std::string &message)
	: std::runtime_error(message) {}


