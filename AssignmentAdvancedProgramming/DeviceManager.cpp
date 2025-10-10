#include "DeviceManager.h"

DeviceManager::DeviceManager(){}

DeviceManager::~DeviceManager(){
	for (SmartDevice* device : devices) {
		delete device;
	}
	devices.clear();
}

void DeviceManager::addDevice(SmartDevice* device) {
	devices.push_back(device);
}

void DeviceManager::deleteDevice(const string& name) {
	for (auto it = devices.begin(); it != devices.end(); it++)
	{
		if ((*it)->getName() == name) {
			delete (*it);
			devices.erase(it);
			break;
		}
	}
}

vector<string> DeviceManager::getDevicesData() const {
	vector<string> data;
	for (SmartDevice* device: devices)
	{
		data.push_back(device->getData());
	}
	return data;
}

vector<SmartDevice*> DeviceManager::getDevices() const {
    return devices;
}


void DeviceManager::loadDevicesFromFile(const string& filename) {
    ifstream file(filename);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        SmartDevice* device = nullptr;
        
        //To get the device type
        string type;
        getline(ss, type, '|');  
        
        //To get the name
        string name;
        getline(ss, name, '|'); 

        if (type == "Light") {
            int brightness;
            ss >> brightness; ss.ignore(); 

            int sleepTimer; 
            ss >> sleepTimer; ss.ignore();

            string state;
            getline(ss, state, '|');

            device = SmartDeviceFactory::createSmartDevice(name, brightness, type);
            if (device) {
                static_cast<Light*>(device)->setSleepTimer(sleepTimer);
                state == "On" ? device->turnOn() : device->turnOff(); 
            }
        }
        else if (type == "Speaker") {
            int volume;
            ss >> volume; ss.ignore();

            string state;
            getline(ss, state, '|');  

            device = SmartDeviceFactory::createSmartDevice(name, volume, type);
            if (device) {
                state == "On" ? device->turnOn() : device->turnOff();
            }
        }
        else if (type == "HeatingThermostat") {
            string scheduleFirst, scheduleSecond, scheduleSate, boostStatus, state;
            getline(ss, scheduleFirst, '|'); 
            getline(ss, scheduleSecond, '|');
            getline(ss, scheduleSate, '|');
            getline(ss, boostStatus, '|');  
            getline(ss, state, '|');  

            device = SmartDeviceFactory::createSmartDevice(name, type);
            if (device) {
                static_cast<HeatingThermostat*>(device)->setSchedule(scheduleFirst, scheduleSecond, scheduleSate);
                state == "On" ? device->turnOn() : device->turnOff();
                if (boostStatus == "Activated") static_cast<HeatingThermostat*>(device)->activateBoostMode();
            }
        }
        else if (type == "TemperatureHumiditySensor") {
            device = SmartDeviceFactory::createSmartDevice(name, type);
        }
        else if (type == "Socket") {
            int sleepTimer;
            ss >> sleepTimer; ss.ignore(); 

            string scheduleFirst, scheduleSecond, scheduleSate, state;
            getline(ss, scheduleFirst, '|');
            getline(ss, scheduleSecond, '|'); 
            getline(ss, scheduleSate, '|');
            getline(ss, state, '|'); 

            device = SmartDeviceFactory::createSmartDevice(name, type);
            if (device) {
                static_cast<Socket*>(device)->setSleepTimer(sleepTimer);
                static_cast<Socket*>(device)->setSchedule(scheduleFirst, scheduleSecond, scheduleSate);
                state == "On" ? device->turnOn() : device->turnOff();
            }
        }
        else if (type == "RadiatorValve") {
            float temperature;
            ss >> temperature; ss.ignore(); 

            string scheduleFirst, scheduleSecond, scheduleSate, state;
            getline(ss, scheduleFirst, '|');
            getline(ss, scheduleSecond, '|');
            getline(ss, scheduleSate, '|');
            getline(ss, state, '|');


            device = SmartDeviceFactory::createSmartDevice(name, temperature);
            if (device) {
                static_cast<RadiatorValve*>(device)->setTemperature(temperature);
                static_cast<RadiatorValve*>(device)->setSchedule(scheduleFirst, scheduleSecond, scheduleSate);
                state == "On" ? device->turnOn() : device->turnOff();
            }
        }

        if (device != nullptr) {
            devices.push_back(device); 
        }
    }

}

void DeviceManager::saveDevicesToFile(const string& filename) {
    ofstream file(filename);
    if (file.is_open()) {
        for (auto device : devices) {
            file << device->getData() << endl; 
        }
        file.close();
    }
    else {
        cout << "\nError saving the file." << endl;
    }
}