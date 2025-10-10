#include "SmartDeviceFactory.h"

SmartDevice* SmartDeviceFactory::createSmartDevice(const string& name, int value, const string& type) {
	if (type == "Light") {
		return new Light(name, value);
	}
	else if (type == "Speaker") {
		return new Speaker(name, value);
	}
	return nullptr;
}

SmartDevice* SmartDeviceFactory::createSmartDevice(const string& name, const string& type) {
	if (type == "HeatingThermostat") {
		return new HeatingThermostat(name);
	}
	else if (type == "TemperatureHumiditySensor") {
		return new TemperatureHumiditySensor(name);
	}
	else if (type == "Socket") {
		return new Socket(name);

	}
	return nullptr;
}

SmartDevice* SmartDeviceFactory::createSmartDevice(const string& name, float temperature) {
	return new RadiatorValve(name, temperature);
}