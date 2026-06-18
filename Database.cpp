#include <iostream>
#include <fstream>
#include "Database.h"

Database::Database()										// Конструктор - выделяем минимальный начальный массив.
{
	capacity = 4;
	size = 0;
	data = new Track[capacity];
}

Database::~Database()										// Деструктор - освобождаем выделенную память.
{
	delete[] data;
}

void Database::resize(int newCapacity)						// Функция расширения массива.
{
	Track* newData = new Track[newCapacity];

	for (int i = 0; i < size; i++)
		newData[i] = data[i];

	delete[] data;
	data = newData;
	capacity = newCapacity;
}

int Database::getNextId() const							// Функция получения свободного id.
														// Возвращает максимальный существующий id + 1.
{
	int maxId = 0;

	for (int i = 0; i < size; i++)
		if (data[i].getId() > maxId)
			maxId = data[i].getId();

	return maxId + 1;
}

void Database::loadFromFile(const string& filename)		// Функция загрузки базы из файла.
{
	ifstream file(filename);

	if (!file)
	{
		cout << "Файл не найден, начинаем с пустой базы.\n";
		return;
	}

	size = 0;

	Track temp;
	while (file >> temp)									// Используется перегруженный operator>>.
	{
		if (size >= capacity)
			resize(capacity * 2);							// Расширяем массив когда место закончилось.

		data[size] = temp;
		size++;
	}

	file.close();
	cout << "Загружено треков: " << size << endl;
}

void Database::saveToFile(const string& filename) const	// Функция сохранения базы в файл.
{
	ofstream file(filename);

	if (!file)
	{
		cout << "Ошибка: не удалось открыть файл для записи.\n";
		return;
	}

	for (int i = 0; i < size; i++)
		file << data[i];									// Используется перегруженный operator<<.

	file.close();
	cout << "База сохранена.\n";
}

void Database::printAll() const								// Функция вывода всех треков на экран.
{
	if (size == 0)
	{
		cout << "База данных пуста.\n";
		return;
	}

	for (int i = 0; i < size; i++)
	{
		cout << "----------------------------------\n";
		cout << "ID       : " << data[i].getId() << endl;
		cout << "Название : " << data[i].getTitle() << endl;
		cout << "Артист   : " << data[i].getArtist() << endl;
		cout << "Жанр     : " << data[i].getGenre() << endl;
		cout << "Год      : " << data[i].getYear() << endl;
		cout << "Длит.    : " << data[i].getDurationMin() << ":" << data[i].getDurationSec() << endl;
		cout << "Рейтинг  : " << data[i].getRating() << endl;
	}

	cout << "----------------------------------\n";
	cout << "Всего треков: " << size << endl;
}

void Database::addTrack()									// Функция добавления нового трека.
{
	if (size >= capacity)
		resize(capacity * 2);								// Расширяем массив перед добавлением, если не хватает места.

	int id = getNextId();
	string title, artist, genre;
	int year, durationMin, durationSec;
	double rating;

	cout << "Название: ";
	cin.ignore();
	getline(cin, title);

	cout << "Артист: ";
	getline(cin, artist);

	cout << "Жанр: ";
	getline(cin, genre);

	cout << "Год выпуска: ";
	while (!(cin >> year))
	{
		cout << "Ошибка. Введите число: ";
		cin.clear();
		cin.ignore();
	}

	cout << "Длительность - минуты: ";
	while (!(cin >> durationMin) || durationMin < 0)
	{
		cout << "Ошибка. Введите неотрицательное число: ";
		cin.clear();
		cin.ignore();
	}

	cout << "Длительность - секунды: ";
	while (!(cin >> durationSec) || durationSec < 0 || durationSec >= 60)
	{
		cout << "Ошибка. Введите число от 0 до 59: ";
		cin.clear();
		cin.ignore();
	}

	cout << "Рейтинг (0.0 - 10.0): ";
	while (!(cin >> rating) || rating < 0 || rating > 10)
	{
		cout << "Ошибка. Введите число от 0 до 10: ";
		cin.clear();
		cin.ignore();
	}

	data[size] = Track(id, title, artist, genre, year, durationMin, durationSec, rating);
	size++;

	cout << "Трек добавлен! ID = " << id << endl;
}

void Database::deleteTrack()								// Функция удаления трека по id.
{
	if (size == 0)
	{
		cout << "База данных пуста.\n";
		return;
	}

	int id;
	cout << "Введите ID трека для удаления: ";
	while (!(cin >> id))
	{
		cout << "Ошибка. Введите число: ";
		cin.clear();
		cin.ignore();
	}

	int found = -1;

	for (int i = 0; i < size; i++)
	{
		if (data[i].getId() == id)
		{
			found = i;
			break;
		}
	}

	if (found == -1)
	{
		cout << "Трек с ID " << id << " не найден.\n";
		return;
	}

	for (int j = found; j < size - 1; j++)
		data[j] = data[j + 1];

	size--;
	cout << "Трек удалён.\n";
}

void Database::editTrack()									// Функция редактирования трека по id.
{
	if (size == 0)
	{
		cout << "База данных пуста.\n";
		return;
	}

	int id;
	cout << "Введите ID трека для редактирования: ";
	while (!(cin >> id))
	{
		cout << "Ошибка. Введите число: ";
		cin.clear();
		cin.ignore();
	}

	int found = -1;

	for (int i = 0; i < size; i++)
	{
		if (data[i].getId() == id)
		{
			found = i;
			break;
		}
	}

	if (found == -1)
	{
		cout << "Трек с ID " << id << " не найден.\n";
		return;
	}

	cout << "Редактирование трека ID=" << id << endl;
	cout << "(нажмите Enter чтобы не менять поле)\n\n";

	string buf;

	cout << "Название [" << data[found].getTitle() << "]: ";
	cin.ignore();
	getline(cin, buf);
	if (!buf.empty())
		data[found].setTitle(buf);

	cout << "Артист [" << data[found].getArtist() << "]: ";
	getline(cin, buf);
	if (!buf.empty())
		data[found].setArtist(buf);

	cout << "Жанр [" << data[found].getGenre() << "]: ";
	getline(cin, buf);
	if (!buf.empty())
		data[found].setGenre(buf);

	cout << "Год [" << data[found].getYear() << "] (0 = не менять): ";
	int num;
	while (!(cin >> num))
	{
		cout << "Ошибка. Введите число: ";
		cin.clear();
		cin.ignore();
	}
	if (num != 0)
		data[found].setYear(num);

	cout << "Минуты [" << data[found].getDurationMin() << "] (0 = не менять): ";
	while (!(cin >> num) || num < 0)
	{
		cout << "Ошибка. Введите неотрицательное число: ";
		cin.clear();
		cin.ignore();
	}
	if (num != 0)
	{
		data[found].setDurationMin(num);

		cout << "Секунды: ";
		int sec;
		while (!(cin >> sec) || sec < 0 || sec >= 60)
		{
			cout << "Ошибка. Введите число от 0 до 59: ";
			cin.clear();
			cin.ignore();
		}
		data[found].setDurationSec(sec);
	}

	cout << "Рейтинг [" << data[found].getRating() << "] (-1 = не менять): ";
	double fnum;
	while (!(cin >> fnum) || (fnum < 0 && fnum != -1) || fnum > 10)
	{
		cout << "Ошибка. Введите число от 0 до 10 (или -1 чтобы не менять): ";
		cin.clear();
		cin.ignore();
	}
	if (fnum >= 0)
		data[found].setRating(fnum);

	cout << "Изменения сохранены.\n";
}

void Database::searchByArtist() const						// Функция поиска по исполнителю.
{
	string query;
	cout << "Введите имя артиста: ";
	cin.ignore();
	getline(cin, query);

	int found = 0;

	for (int i = 0; i < size; i++)
	{
		if (data[i].getArtist() == query)
		{
			cout << "----------------------------------\n";
			cout << "ID       : " << data[i].getId() << endl;
			cout << "Название : " << data[i].getTitle() << endl;
			cout << "Артист   : " << data[i].getArtist() << endl;
			cout << "Жанр     : " << data[i].getGenre() << endl;
			cout << "Год      : " << data[i].getYear() << endl;
			cout << "Длит.    : " << data[i].getDurationMin() << ":" << data[i].getDurationSec() << endl;
			cout << "Рейтинг  : " << data[i].getRating() << endl;
			found++;
		}
	}

	if (found == 0)
		cout << "Ничего не найдено.\n";
	else
		cout << "Найдено: " << found << endl;
}

void Database::searchByGenre() const						// Функция поиска по жанру.
{
	string query;
	cout << "Введите жанр: ";
	cin.ignore();
	getline(cin, query);

	int found = 0;

	for (int i = 0; i < size; i++)
	{
		if (data[i].getGenre() == query)
		{
			cout << "----------------------------------\n";
			cout << "ID       : " << data[i].getId() << endl;
			cout << "Название : " << data[i].getTitle() << endl;
			cout << "Артист   : " << data[i].getArtist() << endl;
			cout << "Жанр     : " << data[i].getGenre() << endl;
			cout << "Год      : " << data[i].getYear() << endl;
			cout << "Длит.    : " << data[i].getDurationMin() << ":" << data[i].getDurationSec() << endl;
			cout << "Рейтинг  : " << data[i].getRating() << endl;
			found++;
		}
	}

	if (found == 0)
		cout << "Ничего не найдено.\n";
	else
		cout << "Найдено: " << found << endl;
}
