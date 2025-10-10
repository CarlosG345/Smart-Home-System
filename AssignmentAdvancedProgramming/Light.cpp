#include "Light.h"

void Light::quickView() const {
	cout << "====== " << getName() << " ======\n";
	cout << "State: " << (isOn()? "On": "Off") << "\n";
	cout << "Brightnes: " << brightness << "%\n";
	cout << "SleepTimer: " << sleepTimer << "\n\n";
}

void Light::featureSet() {
	int option, value;
	do
	{
		system("cls");
		cout << "\033[36mLIGHT - " << getName() << "\033[0m\n";
		cout << "1: Light On/Off\n";
		cout << "2: Adjust brightness\n";
		cout << "3: Set sleep timer\n";
		cout << "4: Manage device\n";
		cout << "5: Back to menu\n";
		cout << "Select and option: ";
		cin >> option;

		switch (option)
		{
		case 1:
			system("cls");
			if (isOn()) {
				turnOff();
				cout << "Light turned off\n"; 
			}
			else {
				turnOn();
				cout << "Light turned on\n";
			}
			_getch();
			break;
		case 2:
			system("cls");
			cout << "Insert the new level of brightness: "; 
			cin >> value;
			adjustBrightness(value);
			cout << "\nThe brightness has been adjust.";
			_getch();
			break;
		case 3:
			system("cls");
			cout << "Insert the new value for the sleep timer (minutes): ";
			cin >> value;
			setSleepTimer(value);
			cout << "\nThe sleep timer has been set.";
			_getch();
			break;
		case 4:
			system("cls");
			manageDeviceMenu();
			break;
		case 5:
			break;
		default:
			system("cls");
			cout << "Invalid Option. Choose a valid option from the list";
			_getch();
			break;
		}
	} while (option != 5);
}

string Light::getData() const {
	return "Light|" + getName() + "|" + to_string(brightness) + "|" + to_string(sleepTimer) + "|" + (isOn() ? "On" : "Off");
}