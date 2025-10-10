#pragma once
#include "SmartDevice.h"
class Light : public SmartDevice
{
public:
	Light(const string& _name, int _brightness);
	void adjustBrightness(int _brightness);
	void setSleepTimer(int _sleepTimer);
	virtual void quickView() const override;
	virtual void featureSet() override;
	virtual string getData() const override;

private:
	int brightness;
	int sleepTimer;
};

inline Light::Light(const string& _name, int _brightness) : SmartDevice(_name), brightness(_brightness), sleepTimer(1) {}

inline void Light::adjustBrightness(int _brightness) { brightness = _brightness; }

inline void Light::setSleepTimer(int _sleepTimer) { sleepTimer = _sleepTimer; }