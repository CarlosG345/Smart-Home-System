#pragma once
#include "SmartDevice.h"
class Speaker : public SmartDevice
{
public:
	Speaker(const string& _name, int _volume);
	void adjustVolume(int _volume);
	virtual void quickView() const override;
	virtual void featureSet() override;
	virtual string getData() const override;

private:
	int volume;
};

inline Speaker::Speaker(const string& _name, int _volume)
	: SmartDevice(_name), volume(_volume) {}

inline void Speaker::adjustVolume(int _volume) { volume = _volume; }
