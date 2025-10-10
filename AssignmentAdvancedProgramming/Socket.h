#pragma once
#include "SmartDevice.h"
class Socket : public SmartDevice
{
public:
	Socket(const string& _name);
	void setSchedule(string day, string time, string state);
	void setSleepTimer(int _sleepTimer);
	void recordData();
	vector<int> getHistoricEnergyUsage() const;
	void generateEnergyUsage() const;
	virtual void quickView() const override;
	virtual void featureSet() override;
	virtual string getData() const override;

private:
	int sleepTimer;
	mutable int energyUsage;
	pair<string, string> schedule;
	string scheduleState;
	mutable vector<int> historicEnergyUsage;
};

inline Socket::Socket(const string& _name)
	: SmartDevice(_name), energyUsage(0), sleepTimer(1), schedule({ "","" }) {}

inline void Socket::setSleepTimer(int _sleepTimer) { sleepTimer = _sleepTimer; }

inline void Socket::recordData() {
	historicEnergyUsage.push_back(energyUsage);
}
inline vector<int> Socket::getHistoricEnergyUsage() const { return historicEnergyUsage; }