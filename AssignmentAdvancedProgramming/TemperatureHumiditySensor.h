#pragma once
#include "SmartDevice.h"

class TemperatureHumiditySensor : public SmartDevice
{
public:
	TemperatureHumiditySensor(const string& _name);
	void recordData();
	vector<pair<float, float>> getHistoricData() const;
	void generateValues() const;
	virtual void quickView() const override;
	virtual void featureSet() override;
	virtual string getData() const override;

private:
	mutable float currentTemperature;
	mutable float currentHumidity;
	mutable vector<pair<float, float>> historicData;
};

inline void TemperatureHumiditySensor::recordData() {
	historicData.push_back({currentTemperature, currentHumidity});
}

inline vector<pair<float, float>> TemperatureHumiditySensor::getHistoricData() const {
	return historicData;
}
