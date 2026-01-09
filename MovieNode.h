#pragma once
struct MovieNode
{
public:
	string data;
	Genre* genre;
	string director;
	Actor* actors;
	float rating;
	int release_date;
	MovieNode(string dir="", Genre* gen=0, string tit="", int year=0, float rat=0, Actor* a=0)
	{
		data = tit;
		genre = gen;
		actors = a;
		director = dir;
		rating = rat;
		release_date = year;
		actors = a;
	}
	void Showdisplay()
	{
		cout << "\nTitle: " << data << "\t" << "Genre: " << genre << "\tDirector: " << director
			<< "\tRating: " << rating << "\tRelease_date: " << release_date<<endl;
	}
};