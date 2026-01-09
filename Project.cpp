#include<iostream>
#include<fstream>
#include<sstream>
using namespace std;
class MovieNode
{
public:
	string title;
	string genre;
	string actor;
	string director;
	float rating;
	int release_date;
	MovieNode()
	{
		title = "";
		genre = "";
		actor = "";
		director = "";
		rating = 0.0;
		release_date = 0;
	}
	MovieNode(string t, string g, string a, string d, float r, int release)
	{
		title = t;
		genre = g;
		actor = a;
		director = d;
		rating = r;
		release_date = release;
	}
	void Showdisplay()
	{
		cout << "\nTitle: " << title << "\t" << "Genre: " << genre << "\tActor: " << actor << "\tDirector: " << director
			<< "\tRating: " << rating << "\tRelease_date: " << release_date;
	}
};
class Node
{
public:
	MovieNode m;
	Node* left;
	Node* right;
	int height;
	Node(MovieNode& m)
	{
		this->m = m;
		left = NULL;
		right = NULL;
		height = 0;
	}
};
class AVL
{
	Node* root;
	int getHeight(Node* n)
	{
		if (n == NULL)return 0;
		return n->height;
	}
	int balancing_Factor(Node* p)
	{
		if (p == NULL)return 0;
		return getHeight(p->left) - getHeight(p->right);
	}
	Node* RR(Node* k1)
	{
		Node* k2 = k1->left;
		k1->left = k2->right;
		k2->right = k1;
		k1->height = max(getHeight(k1->left), getHeight(k1->right)) + 1;
		k2->height = max(getHeight(k2->left), getHeight(k2->right)) + 1;
		return k2;
	}
	Node* LL(Node* k1)
	{
		Node* k2 = k1->right;
		k1->right = k2->left;
		k2->left = k1;
		k1->height = max(getHeight(k1->left), getHeight(k1->right)) + 1;
		k2->height = max(getHeight(k2->left), getHeight(k2->right)) + 1;
		return k2;
	}
	Node* LR(Node* k1)
	{
		k1->left = LL(k1->left);
		return RR(k1);
	}
	Node* RL(Node* k1)
	{
		k1->right = RR(k1->right);
		return LL(k1);
	}
	Node* insert(Node* root, MovieNode& p)
	{
		if (root == NULL)
		{
			Node* nn = new Node(p);
			return nn;
		}
		else
		{
			if (p.title < root->m.title)
			{
				root->left = insert(root->left, p);
			}
			else if (p.title > root->m.title)
			{
				root->right = insert(root->right, p);
			}
			else
			{
				return root;
			}

		}
		root->height = max(getHeight(root->left), getHeight(root->right)) + 1;
		int b = balancing_Factor(root);
		if (b > 1)
		{
			if (p.title < root->m.title)
			{
				root = RR(root);
			}
			else
			{
				root = LR(root);
			}
		}
		else if (b < -1)
		{
			if (p.title > root->m.title)
			{
				root = LL(root);
			}
			else
			{
				root = RL(root);
			}
		}
		return root;
	}
public:
	AVL() :root(NULL) {}
	void insertt(MovieNode& p)
	{
		root = insert(root, p);
	}
	void inorder(Node* p)
	{
		if (p == NULL)return;
		inorder(p->left);
		p->m.Showdisplay();
		inorder(p->right);
	}
	void display()
	{
		inorder(root);
	}
};
int main()
{
	AVL l;
	ifstream file("movie1.csv");
	if (file.is_open())
	{
		string title, genre, actor, director, line, rat, yea;
		float rating;
		int year;
		getline(file, line);
		while (getline(file, line))
		{
			stringstream ss(line);
			getline(ss, title, ',');
			getline(ss, genre, ',');
			getline(ss, actor, ',');
			getline(ss, director, ',');
			getline(ss, rat, ',');
			getline(ss, yea, ',');
			if (rat == "" || rat == " ") rating = 0.0;
			else rating = stof(rat);
			if (yea == "" || yea == " ") year = 0;
			else year = stoi(yea);
			MovieNode m(title, genre, actor, director, rating, year);
			l.insertt(m);
		}
	}
	l.display();
	return 0;
}