#include "RadiatorValve.h"

void RadiatorValve::setSchedule(string day, string time, string state) {
	cout << "The Heating Thermostat is going to turn " << state << ", on " << day << " at " << time << "\n";
	schedule = { day, time };
	scheduleState = state;
}

void RadiatorValve::quickView() const {
	cout << "====== " << getName() << " ======\n";
	cout << "State: " << (isOn() ? "On" : "Off") << "\n";
	cout << "Temperature: " << temperature << "\n";
	if (!schedule.first.empty() && !schedule.second.empty()) {
		cout << "Schedule: " << schedule.first << " at " << schedule.second << "\n\n";
	}
}

void RadiatorValve::featureSet() {
	int option;
	float value;
	string day, time, state;
	do
	{
		system("cls");
		cout << "\033[36mRADIATOR - " << getName() << "\033[0m\n";
		cout << "1: Radiator On/Off\n";
		cout << "2: Adjust temperature\n";
		cout << "3: Set schedule\n";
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
				cout << "Radiator turned off\n";
			}
			else {
				turnOn();
				cout << "Radiator turned on\n";
			}
			_getch();
			break;
		case 2:
			system("cls");
			cout << "Insert the new temperature: ";
			cin >> value;
			setTemperature(value);
			_getch();
			break;
		case 3:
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

string RadiatorValve::getData() const {
	return "RadiatorValve|" + getName() + "|" + to_string(temperature) + "|" +
		schedule.first + "|" + schedule.second + "|" + scheduleState + "|" + (isOn() ? "On" : "Off");
}