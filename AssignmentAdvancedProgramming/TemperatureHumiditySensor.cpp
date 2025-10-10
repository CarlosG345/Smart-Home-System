#include "TemperatureHumiditySensor.h"

TemperatureHumiditySensor::TemperatureHumiditySensor(const string& _name)
	: SmartDevice(_name), currentTemperature(0), currentHumidity(0) {}


void TemperatureHumiditySensor::generateValues() const {
	srand(time(NULL));
	currentTemperature = rand() % 100 + 1;
	currentHumidity = rand() % 100 + 1;
	historicData.push_back({ currentTemperature,currentHumidity });
}
void TemperatureHumiditySensor::quickView() const {
	generateValues();
	cout << "====== " << getName() << " ======\n";
	cout << "Temperature: " << currentTemperature << "C\n";
	cout << "Humidity: " << currentHumidity << "%\n\n";
}

void TemperatureHumiditySensor::featureSet() {
	int option;
	do
	{
		system("cls");
		cout << "\033[36mT&H SENSOR - " << getName() << "\033[0m\n";
		cout << "1: Display data history\n";
		cout << "2: Manage device\n";
		cout << "3: Back to menu\n";
		cout << "Select and option: ";
		cin >> option;

		switch (option)
		{
		case 1:
			system("cls");
			if (historicData.empty()) {
				cout << "There is no data to diplay";
			}
			else {
				for (int i = 0; i < historicData.size(); i++)
				{
					cout << "Temperature: " << historicData[i].first << " - " << "Humidity: " << historicData[i].second << endl;
				}
			}
			_getch();
			break;
		case 2:
			system("cls");
			manageDeviceMenu();
			break;
		case 3:
			break;
		default:
			system("cls");
			cout << "Invalid Option. Choose a valid option from the list";
			_getch();
			break;
		}
	} while (option != 3);
}

string TemperatureHumiditySensor::getData() const {
	string data = "TemperatureHumiditySensor|" + getName();
	return data;
}
