#pragma once
class GenreNode
{
public:
	string data;
	AVL<MovieNode>* movies;
	GenreNode* next;
	GenreNode(string gen = "", GenreNode* b = 0)
	{
		data = gen;
		next = b;
		movies = new AVL<MovieNode>;
	}
	void InsertMovie(MovieNode* m)
	{
		movies->insertt(m);
	}
	void RetriveCoActor(string title)
	{
		/*Node<MovieNode>* temp = movies->search(title);
		GenreNode* temp1 = temp->m->genre->gettail();
		do
		{
			cout << temp1->data << "  ";
			temp1 = temp1->next;
		} while (temp1 != temp->m->genre->gettail());*/
	}
};
class Genre
{
	GenreNode* tail;
public:
	Genre()
	{
		tail = NULL;
	}
	GenreNode* gettail()
	{
		return tail;
	}
	bool Search(string gen)
	{
		GenreNode* temp = tail;
		GenreNode* temp2 = tail;
		do
		{
			if (temp->data == gen)return true;
			temp = temp->next;
		} while (temp != temp2);
		return false;
	}
	GenreNode* insert(string str)
	{
		if (tail == NULL)
		{
			GenreNode* nn = new GenreNode(str);
			tail = nn;
			tail->next = nn;
		}
		else
		{
			GenreNode* nn = new GenreNode(str);
			GenreNode* head = tail->next;
			tail->next = nn;
			tail = nn;
			tail->next = head;
		}
		return tail;
	}
	void show()
	{
		if (tail == NULL)
		{
			cout << "List is empty";
			return;
		}

		GenreNode* head = tail;
		GenreNode* temp = head;

		do
		{
			cout << temp->data << " --> ";
			temp = temp->next;
		} while (temp != head);
	}

};