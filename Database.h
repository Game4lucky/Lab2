#ifndef DATABASE_H
#define DATABASE_H

#include "Track.h"

class Database												// Класс базы данных треков.
//																Хранит динамический массив объектов Track.
{
private:
	Track* data;											// Указатель на динамический массив.
	int size;												// Текущее количество треков.
	int capacity;											// Текущая выделенная ёмкость массива.

	void resize(int newCapacity);							// Расширение массива (аналог realloc, но через new/delete).
	int getNextId() const;									// Получение свободного id.

public:
	Database();												// Конструктор - массив пуст.
	~Database();											// Деструктор - освобождение памяти.

	void loadFromFile(const string& filename);				// Загрузка базы из файла.
	void saveToFile(const string& filename) const;			// Сохранение базы в файл.

	void printAll() const;									// Вывод всех треков.

	void addTrack();										// Добавление трека (ввод с клавиатуры).
	void deleteTrack();										// Удаление трека по id.
	void editTrack();										// Редактирование трека по id.

	void searchByArtist() const;							// Поиск по исполнителю.
	void searchByGenre() const;								// Поиск по жанру.
};

#endif
