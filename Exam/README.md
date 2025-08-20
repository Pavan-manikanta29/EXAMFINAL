## Introduction

Factory Monitor is a console-based C++ project that models industrial machines and their sensors using strong OOP. It validates sensor inputs, computes per-machine health, and raises alerts when health is critical or when required sensors are offline. The application reads machine data from a CSV file, handles errors gracefully via custom exceptions, and prints warnings instead of crashing.

## System Requirements

- **C++ compiler**: g++/MinGW (GCC) with C++17 support, or Clang, or MSVC (VS 2019+)
- **Editor/IDE**: Visual Studio Code (recommended)
- **VS Code extensions**:
  - C/C++ (Microsoft)
  - CMake Tools (optional)
- **Build tools**: Terminal (PowerShell on Windows or Bash on Linux/macOS)
- **OS**: Windows 10+, macOS, or Linux

Build example (from the `Exam` directory):
```bash
# Windows (MinGW)
g++ -std=c++17 -O2 -Wall -Wextra -pedantic \
  main.cpp Sensor.cpp Machine.cpp FactoryMonitor.cpp \
  InvalidSensorException.cpp MissingSensorException.cpp CriticalHealthException.cpp \
  SensorType.cpp Utils.cpp CsvLoader.cpp \
  -o factory_monitor.exe

# Linux/macOS
g++ -std=c++17 -O2 -Wall -Wextra -pedantic \
  main.cpp Sensor.cpp Machine.cpp FactoryMonitor.cpp \
  InvalidSensorException.cpp MissingSensorException.cpp CriticalHealthException.cpp \
  SensorType.cpp Utils.cpp CsvLoader.cpp \
  -o factory_monitor
```
Run:
```bash
./factory_monitor sample.csv
```

## Explanation of Classes and Functions

### SensorType (enum class) and helpers
- **enum class SensorType**: `Temperature`, `Pressure`, `Vibration`.
- **SensorTypeUtils::toString(SensorType)**: Returns canonical string name.
- **SensorTypeUtils::parse(const std::string&)**: Parses string to `SensorType`; throws `InvalidSensorException` on unknown type.
- **SensorTypeUtils::isValid(SensorType)**: Returns whether the type is one of the allowed values.

### InvalidSensorException, MissingSensorException, CriticalHealthException
- Custom exceptions deriving from `std::runtime_error` with meaningful messages.
  - **InvalidSensorException**: Thrown on invalid sensor configuration (e.g., negative reading, unknown type, unrealistic values).
  - **MissingSensorException**: Thrown when a machine is missing at least one of the required sensors.
  - **CriticalHealthException**: Thrown when a machine’s health is below the critical threshold.

### Sensor
- **Attributes**:
  - `id: std::string` — unique identifier of the sensor instance.
  - `type: SensorType` — sensor kind (Temperature/Pressure/Vibration).
  - `reading: double` — latest value.
- **Constructor**:
  - `Sensor(const std::string& id, SensorType type, double reading)` — validates reading for the given type; throws `InvalidSensorException` on invalid input.
- **Methods**:
  - `const std::string& getId() const`
  - `SensorType getType() const`
  - `double getReading() const`
  - `static void validateReading(SensorType type, double reading)` — non-negative checks and sanity limits per type.

### Machine
- **Attributes**:
  - `name: std::string`
  - `typeToSensor: std::map<SensorType, std::shared_ptr<Sensor>>`
- **Constructor**:
  - `explicit Machine(const std::string& name)`
- **Methods**:
  - `const std::string& getName() const`
  - `void addSensor(const std::shared_ptr<Sensor>& sensor)` — stores/updates by `SensorType`.
  - `bool hasSensor(SensorType type) const`
  - `std::shared_ptr<Sensor> getSensor(SensorType type) const`
  - `double computeHealth() const` — Health formula: `100 - (temp/2 + pressure/10 + vibration*20)`.
    - If any required sensor is missing, throws and catches `MissingSensorException` internally, prints "Sensor Offline Warning", then proceeds using defaults (0 for missing).

### FactoryMonitor
- **Attributes**:
  - `machines: std::vector<std::shared_ptr<Machine>>`
- **Methods**:
  - `void addMachine(const std::shared_ptr<Machine>& machine)` — uses `emplace_back` internally.
  - `const std::vector<std::shared_ptr<Machine>>& getMachines() const`
  - `void evaluateMachines() const` — Computes each machine’s health; if `< 50`, throws and catches `CriticalHealthException`, then prints "Critical Machine Failure Risk". Always prints each machine’s health.

### Utils
- **Functions**:
  - `std::string trim(const std::string& s)` — trims whitespace.
  - `std::string toLowerCopy(const std::string& s)` — lowercases a copy.
  - `bool splitCsvSimple(const std::string& line, std::vector<std::string>& fields, std::size_t expectedFields)` — simple comma split + trim.
  - `bool parseDouble(const std::string& s, double& out)` — strict numeric parse.

### CsvLoader
- **Function**:
  - `std::size_t CsvLoader::load(const std::string& filePath, FactoryMonitor& monitor, std::map<std::string, std::shared_ptr<Machine>>& machines)` — Reads CSV, creates machines and sensors, adds them to the monitor. Logs invalid rows and continues. Throws on file open error or when the CSV has no non-empty lines.

## Sample Input/Output

### Sample CSV (`sample.csv`)
```csv
Machine1, Temperature, 95
Machine1, Pressure, 220
Machine1, Vibration, 0.7
Machine2, Temperature, 60
Machine2, Pressure, 400
Machine3, Vibration, 1.2
InvalidMachine, Unknown, -5
```

### Expected Console Output (order may vary by machine ordering but messages remain the same)
```text
Invalid sensor on line 7: Unknown sensor type: 'Unknown'
Critical Machine Failure Risk
Machine 'Machine1' health critical: 16.500000
Sensor Offline Warning
Critical Machine Failure Risk
Machine 'Machine2' health critical: 30.000000
Machine 'Machine1' Health: 16.5
Sensor Offline Warning
Machine 'Machine2' Health: 30
Machine 'Machine3' Health: 76
```
Explanation:
- `Machine1` has all sensors; computed health ≈ 16.5 → prints the critical alert and final health.
- `Machine2` is missing Vibration → prints "Sensor Offline Warning", computes health with defaults (0 for missing), health = 30 → prints critical alert then final health.
- `Machine3` is missing Temperature and Pressure → prints "Sensor Offline Warning" and final health (76), no critical alert.
- The invalid row is reported and skipped.
