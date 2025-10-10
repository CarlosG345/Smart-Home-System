#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <conio.h>
using namespace std;

class SmartDevice
{
public:
	SmartDevice(const string& _name);
	void turnOn();
	void turnOff();
	void setName(const string& _name);
	friend bool compareByName(const SmartDevice* device1, const SmartDevice* device2);
	bool operator<(const SmartDevice& other) const;
	string getName() const;

	virtual ~SmartDevice();
	virtual void quickView() const = 0;
	virtual void featureSet() = 0;
	virtual string getData() const = 0;

protected:
	bool isOn() const;
	void manageDeviceMenu();

private:
	string name;
	bool state; //State represents if the device is On/Off
};

inline SmartDevice::SmartDevice(const string& _name) : name(_name), state(false) {}

inline SmartDevice::~SmartDevice(){}

inline void SmartDevice::turnOn() { state = true; }

inline void SmartDevice::turnOff() { state = false; }

inline void SmartDevice::setName(const string& _name) { name = _name; }

inline string SmartDevice::getName() const { return name; }

inline bool SmartDevice::isOn() const { return state; }

inline bool SmartDevice::operator<(const SmartDevice& other) const {
	return name < other.name;
}

bool compareByName(const SmartDevice* device1, const SmartDevice* device2);

void displayQuickView(const SmartDevice* device);

