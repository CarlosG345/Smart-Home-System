#include "SmartDevice.h"

bool compareByName(const SmartDevice* device1, const SmartDevice* device2) {
	return *device1 < *device2;
}

void displayQuickView(const SmartDevice* device) {
	device->quickView();
}

void SmartDevice::manageDeviceMenu() {
	int option;
	string newName;

	cout << "1: Update name\n";
	cout << "2: Back to menu\n";
	cout << "\nChoose an option: "; cin >> option;

	switch (option)
	{
	case 1:
		system("cls");
		cout << "Write the new name for the device: ";
		cin >> newName;
		setName(newName);
		cout << "\nName has been changed.";
	case 2:
		break;
	default:
		system("cls");
		cout << "Invalid Option. Choose a valid option from the list";
		_getch();
		break;
	}
}
