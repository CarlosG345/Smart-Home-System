#pragma once
#include "SmartDevice.h"
class HeatingThermostat : public SmartDevice
{
public:
	HeatingThermostat(const string& _name);
	void setSchedule(string day, string time, string state);
	void activateBoostMode();
	virtual void quickView() const override;
	virtual void featureSet() override;
	virtual string getData() const override;

private:
	pair<string, string> schedule;
	string scheduleState;
	bool heatingBoost;
};

inline HeatingThermostat::HeatingThermostat(const string& _name)
	: SmartDevice(_name), schedule({"",""}), heatingBoost(false) {}
