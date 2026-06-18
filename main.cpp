#include <iostream>
#include <cstdlib>
#include "Database.h"

using namespace std;

const string DB_FILE = "tracks.db";

int main()
{
	system("chcp 65001 > nul");

	Database db;
	int choice;

	db.loadFromFile(DB_FILE);

	do
	{
		cout << "\n========== Spotify DB ==========\n";
		cout << "1. Показать все треки\n";
		cout << "2. Добавить трек\n";
		cout << "3. Удалить трек\n";
		cout << "4. Редактировать трек\n";
		cout << "5. Поиск по артисту\n";
		cout << "6. Поиск по жанру\n";
		cout << "0. Выход\n";
		cout << "=================================\n";
		cout << "Введите номер: ";

		while (!(cin >> choice))										// Защита от нечислового ввода.
		{
			cout << "Ошибка. Введите число: ";
			cin.clear();
			cin.ignore();
		}

		if (choice == 1)
			db.printAll();
		else if (choice == 2)
			db.addTrack();
		else if (choice == 3)
			db.deleteTrack();
		else if (choice == 4)
			db.editTrack();
		else if (choice == 5)
			db.searchByArtist();
		else if (choice == 6)
			db.searchByGenre();
		else if (choice == 0)
		{
			db.saveToFile(DB_FILE);
			cout << "До свидания!\n";
		}
		else
			cout << "Неверный пункт. Попробуйте снова.\n";

	} while (choice != 0);

	return 0;
}
