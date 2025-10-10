#pragma once
#include "SmartDevice.h"
class RadiatorValve : public SmartDevice
{
public:
	RadiatorValve(const string& _name, float _temperature);
	void setSchedule(string day, string time, string state);
	void setTemperature(float _temperature);
	virtual void quickView() const override;
	virtual void featureSet() override;
	virtual string getData() const override;

private:
	pair<string, string> schedule;
	string scheduleState;
	float temperature;
};

inline RadiatorValve::RadiatorValve(const string& _name, float _temperature)
	: SmartDevice(_name), temperature(_temperature), schedule({ "","" }) {}

inline void RadiatorValve::setTemperature(float _temperature) { temperature = _temperature; }
