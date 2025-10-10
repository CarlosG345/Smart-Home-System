#include "HeatingThermostat.h"

void HeatingThermostat::setSchedule(string day, string time, string state) {
	cout << "\nThe Heating Thermostat is going to turn " << state << ", on " << day << " at " << time << "\n";
	schedule = { day, time };
	scheduleState = state;
}


void HeatingThermostat::activateBoostMode() {
	if (isOn()) {
		if (heatingBoost) {
			cout << "Heating boost is already on\n";
		}
		else {
			heatingBoost = true;
			cout << "The heating boost is going to be on for 1 hour\n";
		}
	}
	else {
		cout << "You have to turn on the device to perform this action.\n";
		heatingBoost = false;
	}
}

void HeatingThermostat::quickView() const {
	cout << "====== " << getName() << " ======\n";
	cout << "State: " << (isOn() ? "On" : "Off") << "\n";
	if (!schedule.first.empty() && !schedule.second.empty()) {
		cout << "Schedule: " << schedule.first << " at " << schedule.second << "\n";
	}
	cout << "Heating Boost: " << (heatingBoost ? "Activated" : "Deactivated") << "\n\n";

}

void HeatingThermostat::featureSet() {
	int option;
	string day, time, state;
	do
	{
		system("cls");
		cout << "\033[36mHEATING - " << getName() << "\033[0m\n";
		cout << "1: Heating On/Off\n";
		cout << "2: Set schedule\n";
		cout << "3: Activate heating boost\n";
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
				cout << "Heating turned off\n";
			}
			else {
				turnOn();
				cout << "Heating turned on\n";
			}
			_getch();
			break;
		case 2:
			system("cls");
			cout << "Insert the day: ";
			cin >> day;

			cout << "\nInsert the time: ";
			cin >> time;

			cout << "\nDo you want to turn the heating on or off?: ";
			cin >> state;

			setSchedule(day, time, state);
			_getch();
			break;
		case 3:
			system("cls");
			activateBoostMode();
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

string HeatingThermostat::getData() const {
	return "HeatingThermostat|" + getName() + "|" + schedule.first + "|" + schedule.second + "|" + scheduleState + "|" +
		(heatingBoost ? "Activated" : "Deactivated") + "|" + (isOn() ? "On" : "Off");
}