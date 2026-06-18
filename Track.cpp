#include "Track.h"

Track::Track()											// Конструктор по умолчанию.
{
	id = 0;
	title = "";
	artist = "";
	genre = "";
	year = 0;
	durationMin = 0;
	durationSec = 0;
	rating = 0.0;
}

Track::Track(int id, const string& title, const string& artist, const string& genre,
			 int year, int durationMin, int durationSec, double rating)	
{
	this->id = id;
	this->title = title;
	this->artist = artist;
	this->genre = genre;
	this->year = year;
	this->durationMin = durationMin;
	this->durationSec = durationSec;
	this->rating = rating;
}

// ------------------------------------------
//  ГЕТТЕРЫ
// ------------------------------------------

int Track::getId() const { return id; }
string Track::getTitle() const { return title; }
string Track::getArtist() const { return artist; }
string Track::getGenre() const { return genre; }
int Track::getYear() const { return year; }
int Track::getDurationMin() const { return durationMin; }
int Track::getDurationSec() const { return durationSec; }
double Track::getRating() const { return rating; }

// ------------------------------------------
//  СЕТТЕРЫ
// ------------------------------------------

void Track::setId(int id) { this->id = id; }
void Track::setTitle(const string& title) { this->title = title; }
void Track::setArtist(const string& artist) { this->artist = artist; }
void Track::setGenre(const string& genre) { this->genre = genre; }
void Track::setYear(int year) { this->year = year; }
void Track::setDurationMin(int durationMin) { this->durationMin = durationMin; }
void Track::setDurationSec(int durationSec) { this->durationSec = durationSec; }
void Track::setRating(double rating) { this->rating = rating; }

// ------------------------------------------
//  ПЕРЕГРУЗКА ОПЕРАТОРОВ ПОТОКА
// ------------------------------------------

ostream& operator<<(ostream& out, const Track& t)			// Перегрузка вывода в поток.
{
	out << t.id << endl;
	out << t.title << endl;
	out << t.artist << endl;
	out << t.genre << endl;
	out << t.year << endl;
	out << t.durationMin << endl;
	out << t.durationSec << endl;
	out << t.rating << endl;

	return out;
}

istream& operator>>(istream& in, Track& t)					// Перегрузка ввода из потока.
{
	in >> t.id;
	in.ignore();
	getline(in, t.title);
	getline(in, t.artist);
	getline(in, t.genre);
	in >> t.year;
	in >> t.durationMin;
	in >> t.durationSec;
	in >> t.rating;

	return in;
}
