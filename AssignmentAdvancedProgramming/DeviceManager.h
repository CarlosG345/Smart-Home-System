#pragma once
#include <fstream>
#include <sstream>
#include "SmartDeviceFactory.h"
#include "SmartDevice.h"

class DeviceManager
{
public:
	DeviceManager();
	~DeviceManager();

	void addDevice(SmartDevice* device);
	void deleteDevice(const string& name);
	vector<string> getDevicesData() const;
	vector<SmartDevice*> getDevices() const;
	void loadDevicesFromFile(const string& filename);
	void saveDevicesToFile(const string& filename);
private:
	vector<SmartDevice*> devices;
};

