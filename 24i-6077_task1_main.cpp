#include "Assembler.h"
using namespace std;
int main()
{
	AVL<MovieNode> l;
	HashTable<ActorNode> actor_table;
	HashTable<GenreNode> genre_table;
	Graph gra;
	ifstream file("movie_metadata.csv");
	if (file.is_open())
	{
		string rubish,director, actor2, genre, actor1, title, year, rating, actor3, line;
		float rating1;
		int years;
		int aa = 0;
		getline(file, line);
		while (getline(file, line))             // Extracting features to work on
		{
			stringstream ss(line);
			getline(ss,rubish,',');
			getline(ss, director, ',');
			for (int i = 0; i < 4; i++)
			getline(ss, rubish, ',');
			getline(ss, actor2, ',');
			for (int i = 0; i < 2; i++)
			getline(ss, rubish, ',');
			getline(ss, genre, ',');
			getline(ss, actor1, ',');
			getline(ss, title, ',');
			for (int i = 0; i < 2; i++)
			getline(ss, rubish, ',');
			getline(ss, actor3, ',');
			for (int i = 0; i < 8; i++)
			getline(ss, rubish, ',');
			getline(ss, year, ',');
			getline(ss, rubish, ',');
			getline(ss, rating, ',');
			for (int i = 0; i < 2; i++)
			getline(ss, rubish, ',');
			title = Validater2(title);
			director=Validater2(director);
			actor1 = Validater2(actor1);                  //Validating that actors are in correct format
			actor2 = Validater2(actor2);
			actor3 = Validater2(actor3);
			if (Equal(actor1, actor2))actor2 = "";
			if (Equal(actor1, actor3))actor3 = "";
			if (Equal(actor2, actor3))actor3 = "";
			if (Validater(rating))                     //Validating that rating is in correct format
			{
				rating1 = stof(rating);
			}
			else
			{
				rating1 = 0.0;
			}
			if (Validater(year))//Validating that years are in correct format
			{
				years = stoi(year);
			}
			else
			{
				years = 0;
			}
			if (title == "" || title == " ")continue;
			Genre* g = new Genre;
			stringstream dd(genre);
			string split = "";
			while (getline(dd, split, '|'))                   //Extracting genres and adding them to list
			{ 
				GenreNode* temp4 = g->insert(split);
				if (!genre_table.Search(split))
					genre_table.insert(temp4,temp4->data);
			}
			Actor* a=new Actor;
			ActorNode* temp1=0;
			if ((actor1 != "" or actor1 != " ")and !a->Search(actor1)) //Adding acotrs in actors list and hashtable
			{
				temp1 = a->insert(actor1);
				if (!actor_table.Search(actor1))
					actor_table.insert(temp1,temp1->data);
			}
			if ((actor2 != "" or actor2 != " ")and !a->Search(actor2))
			{
				temp1=a->insert(actor2);
				if (!actor_table.Search(actor2))
					actor_table.insert(temp1,temp1->data);
			}
			if ((actor3 != "" or actor3 != " ")and !a->Search(actor3))
			{
				temp1=a->insert(actor3);
				if (!actor_table.Search(actor3))
					actor_table.insert(temp1,temp1->data);
			}
			MovieNode* m = new MovieNode(director, g, title, years, rating1, a);
			//ActorNode* temp2 = a->gettail();
			//temp1 = temp2;
			//do                  //  Appending movie in actors movies tree
			//{
			//	ActorNode* temp3 = actor_table.Search(temp2->data);
			//	temp3->InsertMovie(m);
			//	temp2->movies = temp3->movies;
			//	temp2 = temp2->next;
			//} while (temp2 != temp1);
			GenreNode* temp5 = g->gettail();
			GenreNode* temp6 = g->gettail();
			do                  //  Appending movie in genre movies tree
			{
				GenreNode* temp7 = genre_table.Search(temp5->data);
				temp7->InsertMovie(m);
				temp5->movies = temp7->movies;
				temp5 = temp5->next;
			} while (temp5 != temp6);
			l.insertt(m);
			gra.InsertNode(m);
		}
	}
	gra.AddEdges(); 
	gra.Recommend("Avatar");
	gra.ShortestPath("Avatar", "Edge of Tomorrow");
	return 0;
}