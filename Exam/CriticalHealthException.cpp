#include "CriticalHealthException.h"

CriticalHealthException::CriticalHealthException(const std::string &message)
	: std::runtime_error(message) {}


