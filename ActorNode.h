#pragma once
struct Movie_list
{
	MovieNode* movie;
	Movie_list* next;
	Movie_list(MovieNode* a=0,Movie_list* b=0)
	{
		movie = a;
		next = b;
	}
};
struct ActorNode
{
	string data;
	AVL<MovieNode>* movies;
	ActorNode* next;
	ActorNode(string act = "",ActorNode* b=0)
	{
		data = act;
		next = b;
		movies = new AVL<MovieNode>;
	}
	void InsertMovie(MovieNode* m)
	{
		movies->insertt(m);
	}
	void RetriveCoActor(string title)
	{
		/*Node<MovieNode>* temp=movies->search(title);
		ActorNode* temp1=temp->m->actors->gettail();
		do
		{
			cout << temp1->data << "  ";
			temp1 = temp1->next;
		} while (temp1 != temp->m->actors->gettail());*/
	}
};
class Actor
{
	ActorNode* tail;
public:
	Actor()
	{
		tail = NULL;
	}
	ActorNode* gettail()
	{
		return tail;
	}
	bool Search(string act)
	{
		if (!tail)return false;
		ActorNode* temp = tail;
		ActorNode* temp2 = tail;
		do
		{
			if (temp->data == act)return true;
			temp = temp->next;
		} while (temp != temp2);
		return false;
	}
	ActorNode* insert(string str)
	{
		if (tail == NULL)
		{
			ActorNode* nn = new ActorNode(str);
			tail = nn;
			tail->next = nn;
		}
		else
		{
			ActorNode* nn = new ActorNode(str);
			ActorNode* head = tail->next;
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

		ActorNode* head = tail->next;
		ActorNode* temp = head;

		do
		{
			cout << temp->data << " --> ";
			temp = temp->next;
		} while (temp != head);
	}

};