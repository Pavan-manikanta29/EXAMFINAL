#include "SensorType.h"
#include <algorithm>
#include <cctype>
#include "InvalidSensorException.h"

static std::string toLowerCopyLocal(const std::string &s) {
	std::string out = s;
	std::transform(out.begin(), out.end(), out.begin(), [](unsigned char ch){ return static_cast<char>(std::tolower(ch)); });
	return out;
}

bool SensorTypeUtils::isValid(SensorType type) {
	switch (type) {
		case SensorType::Temperature:
		case SensorType::Pressure:
		case SensorType::Vibration:
			return true;
		default:
			return false;
	}
}

std::string SensorTypeUtils::toString(SensorType type) {
	switch (type) {
		case SensorType::Temperature: return "Temperature";
		case SensorType::Pressure: return "Pressure";
		case SensorType::Vibration: return "Vibration";
		default: return "";
	}
}

SensorType SensorTypeUtils::parse(const std::string &typeStr) {
	std::string lowered = toLowerCopyLocal(typeStr);
	if (lowered == "temperature") return SensorType::Temperature;
	if (lowered == "pressure") return SensorType::Pressure;
	if (lowered == "vibration") return SensorType::Vibration;
	throw InvalidSensorException("Unknown sensor type: '" + typeStr + "'");
}


