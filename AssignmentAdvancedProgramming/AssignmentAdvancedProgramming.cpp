#include <iostream>
#include <iterator>
#include <crtdbg.h>
#include <algorithm>
#include "SmartDevice.h" 
#include "SmartDeviceFactory.h"
#include "DeviceManager.h"
#include "Light.h"
#include "Speaker.h"

void displayMainMenu() {
	cout << "==== Main Menu ====\n";
	cout << "1: List devices\n";
	cout << "2: Sort by name\n";
	cout << "3: Sort by device type\n";
	cout << "4: Select device to interact with it's full feature  set\n";
	cout << "5: Add device\n";
	cout << "6. Delete device\n";
	cout << "9: Exit\n";
	cout << "\nSelect and option: ";
}

void getListOfDevices(const vector<SmartDevice*>& devices) {
	vector<SmartDevice*>::const_iterator it(devices.begin());
	if (devices.empty()) {
		cout << "There are no devices created\n";
	} 
	else {
		while (it!=devices.end())
		{
			(*it++)->quickView();
		}
	}
}

void sortDevicesByName(vector<SmartDevice*> devices) {
	if (devices.empty()) {
		cout << "There are no devices created\n\n";
	}
	else {
		sort(devices.begin(), devices.end(), compareByName);
		for_each(devices.begin(), devices.end(), displayQuickView);
	}
}

void sortDevicesByType(const vector<SmartDevice*>& devices, const type_info& type) {
	vector<SmartDevice*> temp;
	for (int i = 0; i < devices.size(); i++)
	{
		if (typeid(*devices.at(i)).name() == type.name()) {
			temp.push_back(devices.at(i));
		}
	}
	sortDevicesByName(temp);
}

void sortDevicesByTypeAndName(const vector<SmartDevice*>& devices) {
	if (devices.empty()) {
		cout << "There are no devices created\n";
	}
	else
	{
		cout << "\033[36mFor light devices\033[0m\n";
		sortDevicesByType(devices, typeid(Light));
		cout << "\033[36mFor temperature and humidity sensor devices\033[0m\n";
		sortDevicesByType(devices, typeid(TemperatureHumiditySensor));
		cout << "\033[36mFor speaker devices\033[0m\n";
		sortDevicesByType(devices, typeid(Speaker));
		cout << "\033[36mFor heating thermostat devices\033[0m\n";
		sortDevicesByType(devices, typeid(HeatingThermostat));
		cout << "\033[36mFor socket devices\033[0m\n";
		sortDevicesByType(devices, typeid(Socket));
		cout << "\033[36mFor radiator devices\033[0m\n";
		sortDevicesByType(devices, typeid(RadiatorValve));
	}
}

void deviceInteraction(const vector<SmartDevice*>& devices) {
	int choice;

	if (devices.empty()) {
		cout << "The list of devices is empty";
		_getch();
		return;
	}
	else {
		for (int i = 0; i < devices.size(); i++)
		{
			cout << i + 1 << ": " << devices[i]->getName() << "\n";
		}
		do
		{
			cout << "\nSelect the device you want to intercat with: ";
			cin >> choice;
			if (choice > 0 && choice <= devices.size()) {
				break;
			}
			else {
				cout << "\nInvalid option. Choose a valid option from the list.\n";
			}

		} while (choice < 1 || choice > devices.size());

		devices[choice - 1]->featureSet();
	}

}

bool deviceNameValidation(const vector<SmartDevice*>& devices, const string& name) {
	for (auto device : devices) {
		if (device->getName() == name) return true;		
	}
	return false;
}

void devicesMenu() {
	system("cls");
	cout << "1. Light" << endl;
	cout << "2. Temperature and humidity sensor" << endl;
	cout << "3. Speaker" << endl;
	cout << "4. Heating Thermostat" << endl;
	cout << "5. Socket" << endl;
	cout << "6. Radiator valve" << endl;
	cout << "\nChoose a device to add: ";
}

void addDevice(DeviceManager& _deviceManager) {
	int option;
	string deviceName;
	bool isValidName = false;
	SmartDevice* newDevice = nullptr;

	do
	{
		system("cls");
		devicesMenu();
		cin >> option;
	} while (option < 1 || option > 6);


	do
	{
		system("cls");
		cout << "Enter a unique device name: ";
		cin >> deviceName;
		if (deviceNameValidation(_deviceManager.getDevices(), deviceName)) {
			cout << "\nThis name is already taken. Please choose another one.\n";
			_getch();
		}
		else {
			isValidName = true;
		}
	} while (!isValidName);

	switch (option)
	{
	case 1:
		int brightness;
		cout << "Enter brightness level (0-100): ";
		cin >> brightness;
		newDevice = SmartDeviceFactory::createSmartDevice(deviceName, brightness, "Light");
		break;
	case 2:
		newDevice = SmartDeviceFactory::createSmartDevice(deviceName, "TemperatureHumiditySensor");
		break;
	case 3:
		int volume; 
		cout << "Enter the level of volume (0-100): ";
		cin >> volume;
		newDevice = SmartDeviceFactory::createSmartDevice(deviceName, volume, "Speaker");
		break;
	case 4:
		newDevice = SmartDeviceFactory::createSmartDevice(deviceName, "HeatingThermostat");
		break;
	case 5:
		newDevice = SmartDeviceFactory::createSmartDevice(deviceName, "Socket");
		break;
	case 6:
		float temperature;
		cout << "Enter the temperature (5-30): ";
		cin >> temperature;
		newDevice = SmartDeviceFactory::createSmartDevice(deviceName, temperature);
	default:
		system("cls");
		cout << "Invalid Option. Choose a valid option from the list";
		_getch();
		break;
	}

	if (newDevice) {
		_deviceManager.addDevice(newDevice);
		cout << "\nDevice added\n";
	}
}

void deleteDevice(DeviceManager& _deviceManager) {
	int choice;
	if (_deviceManager.getDevices().empty()) {
		cout << "The list of devices is empty";
		_getch();
		return;
	}
	else {
		for (int i = 0; i < _deviceManager.getDevices().size(); i++)
		{
			cout << i + 1 << ": " << _deviceManager.getDevices()[i]->getName() << "\n";
		}
		do
		{
			cout << "\nSelect the device you want to delete: ";
			cin >> choice;
			if (choice > 0 && choice <= _deviceManager.getDevices().size()) {
				break;
			}
			else {
				cout << "\nInvalid option. Choose a valid option from the list.\n";
			}

		} while (choice < 1 || choice > _deviceManager.getDevices().size());

		_deviceManager.deleteDevice(_deviceManager.getDevices()[choice - 1]->getName());
		cout << "\nDevice deleted.";
	}
}

int main()
{
#ifdef _DEBUG
	onexit(_CrtDumpMemoryLeaks); 
	//_CrtSetBreakAlloc(172);

#endif
	DeviceManager deviceManager;
	deviceManager.loadDevicesFromFile("devices.txt");

	int mainMenuOption;
	do
	{
		system("cls");
		displayMainMenu();
		cin >> mainMenuOption;

		switch (mainMenuOption)
		{
		case 1:
			system("cls");
			getListOfDevices(deviceManager.getDevices());
			_getch();
			break;
		case 2:
			system("cls");
			sortDevicesByName(deviceManager.getDevices());
			_getch();
			break;
		case 3:
			system("cls");
			sortDevicesByTypeAndName(deviceManager.getDevices());
			_getch();
			break;
		case 4:
			system("cls");
			deviceInteraction(deviceManager.getDevices());
			break;
		case 5:
			system("cls");
			addDevice(deviceManager);
			_getch();
			break;
		case 6:
			system("cls");
			deleteDevice(deviceManager);
			_getch();
		case 9:
			cout << "\nSaving the data and exiting";
			break;
		default:
			system("cls");
			cout << "Invalid Option. Choose a valid option from the list";
			_getch();
			break;
		}
	} while (mainMenuOption != 9);

	deviceManager.saveDevicesToFile("devices.txt");
	
}
 