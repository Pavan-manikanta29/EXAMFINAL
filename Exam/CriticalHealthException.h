#ifndef CRITICAL_HEALTH_EXCEPTION_H
#define CRITICAL_HEALTH_EXCEPTION_H

#include <stdexcept>
#include <string>

class CriticalHealthException : public std::runtime_error {
public:
	explicit CriticalHealthException(const std::string &message);
};

#endif // CRITICAL_HEALTH_EXCEPTION_H


