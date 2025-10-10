#include "Socket.h"

void Socket::setSchedule(string day, string time, string state) {
	cout << "The Heating Thermostat is going to turn " << state << ", on " << day << " at " << time << "\n";
	schedule = { day, time };
	scheduleState = state;
}

void Socket::generateEnergyUsage() const {
	srand(time(NULL));
	energyUsage = rand() % 100 + 1;
	historicEnergyUsage.push_back(energyUsage);
}

void Socket::quickView() const {
	generateEnergyUsage();
	cout << "====== " << getName() << " ======\n";
	cout << "State: " << (isOn() ? "On" : "Off") << "\n";
	if (!schedule.first.empty() && !schedule.second.empty()) {
		cout << "Schedule: " << schedule.first << " at " << schedule.second << "\n";
	}
	cout << "SleepTimer: " << sleepTimer << "\n";
	cout << "Current energy usage: " << energyUsage << "\n\n";
}

void Socket::featureSet() {
	int option, value;
	string day, time, state;
	do
	{
		system("cls");
		cout << "\033[36mSOCKET - " << getName() << "\033[0m\n";
		cout << "1: Socket On/Off\n";
		cout << "2: Set schedule\n";
		cout << "3: Set sleep timer\n";
		cout << "4: Display data history\n";
		cout << "5: Manage device\n";
		cout << "6: Back to menu\n";
		cout << "Select and option: ";
		cin >> option;

		switch (option)
		{
		case 1:
			system("cls");
			if (isOn()) {
				turnOff();
				cout << "Socket turned off\n";
			}
			else {
				turnOn();
				cout << "Socket turned on\n";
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
			cout << "Insert the new value for the sleep timer (minutes): ";
			cin >> value;
			setSleepTimer(value);
			_getch();
			break;
		case 4:
			system("cls");
			if (historicEnergyUsage.empty()) {
				cout << "There is no data to diplay";
			}
			else {
				for (int i = 0; i < historicEnergyUsage.size(); i++)
				{
					cout << "Energy usage: " << historicEnergyUsage[i] << "V" << endl;
				}
			}
			_getch();
			break;
		case 5:
			system("cls");
			manageDeviceMenu();
			break;
		case 6:
			break;
		default:
			system("cls");
			cout << "Invalid Option. Choose a valid option from the list";
			_getch();
			break;
		}
	} while (option != 6);
}

string Socket::getData() const {
	string data = "Socket|" + getName() + "|" + to_string(sleepTimer) + "|" + schedule.first + "|" + schedule.second + "|" + scheduleState + "|" + (isOn() ? "On" : "Off");

	return data;
}