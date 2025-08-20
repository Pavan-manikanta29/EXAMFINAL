#include <cassert>
#include <iostream>
#include <sstream>
#include <map>
#include <memory>

#include "Sensor.h"
#include "Machine.h"
#include "FactoryMonitor.h"
#include "SensorType.h"
#include "CsvLoader.h"

// Helper to capture cerr output for alert verification
class CerrCapture {
public:
	CerrCapture() : oldBuf(std::cerr.rdbuf(ss.rdbuf())) {}
	~CerrCapture() { std::cerr.rdbuf(oldBuf); }
	std::string str() const { return ss.str(); }
private:
	std::stringstream ss;
	std::streambuf *oldBuf;
};

static double computeHealth(double temp, double pressure, double vibration) {
	double h = 100.0 - (temp / 2.0 + pressure / 10.0 + vibration * 20.0);
	if (h < 0) h = 0;
	if (h > 100) h = 100;
	return h;
}

static void test_critical_health_alert() {
	auto m = std::make_shared<Machine>("M1");
	m->addSensor(std::make_shared<Sensor>("M1:T", SensorType::Temperature, 120));
	m->addSensor(std::make_shared<Sensor>("M1:P", SensorType::Pressure, 250));
	m->addSensor(std::make_shared<Sensor>("M1:V", SensorType::Vibration, 1.5));

	FactoryMonitor fm;
	fm.addMachine(m);
	CerrCapture cap;
	fm.evaluateMachines();
	std::string out = cap.str();
	assert(out.find("Critical Machine Failure Risk") != std::string::npos);
	double health = computeHealth(120, 250, 1.5);
	assert(health < 50.0);
}

static void test_missing_sensor_warning() {
	auto m = std::make_shared<Machine>("M2");
	m->addSensor(std::make_shared<Sensor>("M2:T", SensorType::Temperature, 70));
	// Missing Pressure or Vibration
	FactoryMonitor fm;
	fm.addMachine(m);
	CerrCapture cap;
	fm.evaluateMachines();
	std::string out = cap.str();
	assert(out.find("Sensor Offline Warning") != std::string::npos);
}

static void test_factory_average_health() {
	auto m1 = std::make_shared<Machine>("A");
	// health = 60 -> sum = 40 (0/2 + 200/10 + 1.0*20)
	m1->addSensor(std::make_shared<Sensor>("A:T", SensorType::Temperature, 0));
	m1->addSensor(std::make_shared<Sensor>("A:P", SensorType::Pressure, 200));
	m1->addSensor(std::make_shared<Sensor>("A:V", SensorType::Vibration, 1.0));
	double h1 = m1->computeHealth();

	auto m2 = std::make_shared<Machine>("B");
	// health = 30 -> sum = 70 (0/2 + 300/10 + 2.0*20)
	m2->addSensor(std::make_shared<Sensor>("B:T", SensorType::Temperature, 0));
	m2->addSensor(std::make_shared<Sensor>("B:P", SensorType::Pressure, 300));
	m2->addSensor(std::make_shared<Sensor>("B:V", SensorType::Vibration, 2.0));
	double h2 = m2->computeHealth();

	double avg = (h1 + h2) / 2.0;
	assert(static_cast<int>(avg + 0.5) == 45); // round to nearest
}

static void test_boundary_no_alert_at_50() {
	auto m = std::make_shared<Machine>("C");
	// Solve for values to hit exactly 50: temp/2 + pressure/10 + vibration*20 = 50
	// Use temp=0, pressure=300, vibration=0 -> 0 + 30 + 0 = 30, need 20 from vibration => v=1.0
	m->addSensor(std::make_shared<Sensor>("C:T", SensorType::Temperature, 0));
	m->addSensor(std::make_shared<Sensor>("C:P", SensorType::Pressure, 300));
	m->addSensor(std::make_shared<Sensor>("C:V", SensorType::Vibration, 1.0));

	FactoryMonitor fm;
	fm.addMachine(m);
	CerrCapture cap;
	fm.evaluateMachines();
	std::string out = cap.str();
	assert(out.find("Critical Machine Failure Risk") == std::string::npos);
	double h = m->computeHealth();
	assert(static_cast<int>(h) == 50);
}

static void test_empty_csv_throws() {
	FactoryMonitor fm;
	std::map<std::string, std::shared_ptr<Machine>> machines;
	bool threw = false;
	try {
		CsvLoader::load("empty.csv", fm, machines);
	} catch (const std::exception &) {
		threw = true;
	}
	assert(threw);
}

int main() {
	test_critical_health_alert();
	test_missing_sensor_warning();
	test_factory_average_health();
	test_boundary_no_alert_at_50();
	test_empty_csv_throws();
	std::cout << "All tests passed.\n";
	return 0;
}


