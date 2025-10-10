#pragma once
#include "SmartDevice.h"
#include "Light.h"
#include "TemperatureHumiditySensor.h"
#include "Speaker.h"
#include "HeatingThermostat.h"
#include "Socket.h"
#include "RadiatorValve.h"

class SmartDeviceFactory
{
public:
	//For Light and Speaker 
	static SmartDevice* createSmartDevice(const string& name, int value, const string& type);

	//For Heating Thermostat, Temperature and Humidty Sensor and Socket
	static SmartDevice* createSmartDevice(const string& name, const string& type);

	//For Radiator Valve
	static SmartDevice* createSmartDevice(const string& name, float temperature);
};
