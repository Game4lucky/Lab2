#ifndef TRACK_H
#define TRACK_H

#include <iostream>
#include <string>

using namespace std;

class Track													// Класс трека. Все поля приватные.
{
private:
	int id;
	string title;
	string artist;
	string genre;
	int year;
	int durationMin;
	int durationSec;
	double rating;

public:
	Track();												// Конструктор по умолчанию.
	Track(int id, const string& title, const string& artist, const string& genre,
		  int year, int durationMin, int durationSec, double rating);	// Конструктор с параметрами.

	// Геттеры - доступ к приватным полям на чтение.
	int getId() const;
	string getTitle() const;
	string getArtist() const;
	string getGenre() const;
	int getYear() const;
	int getDurationMin() const;
	int getDurationSec() const;
	double getRating() const;

	// Сеттеры - доступ к приватным полям на запись.
	void setId(int id);
	void setTitle(const string& title);
	void setArtist(const string& artist);
	void setGenre(const string& genre);
	void setYear(int year);
	void setDurationMin(int durationMin);
	void setDurationSec(int durationSec);
	void setRating(double rating);

	// Перегрузка операторов потока (объявлены как friend, реализация в Track.cpp).
	friend ostream& operator<<(ostream& out, const Track& t);
	friend istream& operator>>(istream& in, Track& t);
};

#endif
