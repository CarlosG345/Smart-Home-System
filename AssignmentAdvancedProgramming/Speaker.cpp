#include "Speaker.h"

void Speaker::quickView() const {
	cout << "====== " << getName() << " ======\n";
	cout << "State: " << (isOn() ? "Is playing" : "Is paused") << "\n";
	cout << "Volume: " << volume << "\n\n";
}

void Speaker::featureSet() {
	int option, value;
	do
	{
		system("cls");
		cout << "\033[36mSPEAKER - " << getName() << "\033[0m\n";
		cout << "1: Play/Pause Speaker\n";
		cout << "2: Adjust volume\n";
		cout << "3: Manage device\n";
		cout << "4: Back to menu\n";
		cout << "Select and option: ";
		cin >> option;

		switch (option)
		{
		case 1:
			system("cls");
			if (isOn()) {
				turnOff();
				cout << "Speaker paused\n";
			}
			else {
				turnOn();
				cout << "Speaker is playing now\n";
			}
			_getch();
			break;
		case 2:
			system("cls");
			cout << "Insert the new level of volume: ";
			cin >> value;
			adjustVolume(value);
			cout << "\nThe volume has been adjust.";
			_getch();
			break;
		case 3:
			system("cls");
			manageDeviceMenu();
			break;
		case 4:
			break;
		default:
			system("cls");
			cout << "Invalid Option. Choose a valid option from the list";
			_getch();
			break;
		}
	} while (option != 4);

}

string Speaker::getData() const {
	return "Speaker|" + getName() + "|" + to_string(volume) + "|" + (isOn() ? "On" : "Off");
}