#pragma once
template <class T>
struct Node
{
	T* m;
	Node* left;
	Node* right;
	int height;
	Node(T* m)
	{
		this->m = m;
		left = NULL;
		right = NULL;
		height = 0;
	}
};
template <class T>
class AVL
{
	Node<T>* root;
	int getHeight(Node<T>* n)
	{
		if (n == NULL)return 0;
		return n->height;
	}
	int balancing_Factor(Node<T>* p)
	{
		if (p == NULL)return 0;
		return getHeight(p->left) - getHeight(p->right);
	}
	Node<T>* RR(Node<T>* k1)
	{
		Node<T>* k2 = k1->left;
		k1->left = k2->right;
		k2->right = k1;
		k1->height = max(getHeight(k1->left), getHeight(k1->right)) + 1;
		k2->height = max(getHeight(k2->left), getHeight(k2->right)) + 1;
		return k2;
	}
	Node<T>* LL(Node<T>* k1)
	{
		Node<T>* k2 = k1->right;
		k1->right = k2->left;
		k2->left = k1;
		k1->height = max(getHeight(k1->left), getHeight(k1->right)) + 1;
		k2->height = max(getHeight(k2->left), getHeight(k2->right)) + 1;
		return k2;
	}
	Node<T>* LR(Node<T>* k1)
	{
		k1->left = LL(k1->left);
		return RR(k1);
	}
	Node<T>* RL(Node<T>* k1)
	{
		k1->right = RR(k1->right);
		return LL(k1);
	}
	int Checker(string &a, string &b)
	{
		int i = 0;
		for (i; i < a.length() && i < b.length(); i++)
		{
			if (a[i] == b[i])continue;
			if (a[i] < b[i])
			{
				return 1;
			}
			if (a[i] > b[i])
			{
				return 2;
			}
		}
		if ((i == a.length()) && (i == b.length()))
			return 0;
		if (i == a.length())return 1;
		else return 2;
	}
	Node<T>* insert(Node<T>* root, T* p)
	{
		if (root == NULL)
		{
			Node<T>* nn = new Node<T>(p);
			return nn;
		}
		else
		{
			if (Checker(p->data, root->m->data) == 1)
			{
				root->left = insert(root->left, p);
			}
			else if (Checker(p->data, root->m->data) == 2)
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
			if (Checker(p->data, root->left->m->data) == 1)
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
			if (Checker(p->data, root->right->m->data) == 2)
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
	///////////////////////////////////////////////
	void find_min_Helper(Node<T>* node, Node<T>*& minNode)
	{
		if (node == NULL)
		{
			return;
		}
		int val = Checker(node->m->title, minNode->m->title);
		if (val == 1)
		{
			minNode = node;
		}
		find_min_Helper(node->left, minNode);
		find_min_Helper(node->right, minNode);
	}
	Node<T>* find_min(Node<T>* node)
	{
		if (node == NULL)return NULL;
		Node* minNode = node;
		find_min_Helper(node, minNode);
		return minNode;
	}
	Node<T>* deletion_helper(Node<T>* n, string title)
	{
		if (n == NULL)return NULL;
		int val = Checker(title, n->m->title);
		// Traversing to find the deleted node
		if (val == 1)
		{
			n->left = deletion_helper(n->left, title);
		}
		else if (val == 2)
		{
			n->right = deletion_helper(n->right, title);
		}
		// Now execute the three cases for deletion
		else
		{
			if (n->left == NULL && n->right == NULL)
			{
				delete n;
				return NULL;
			}
			else if (n->left == NULL && n->right != NULL)
			{
				Node* temp = n->right;
				delete n;
				return temp;
			}
			else if (n->right == NULL && n->left != NULL)
			{
				Node* temp = n->left;
				delete n;
				return temp;
			}
			else
			{
				Node* temp = find_min(n->right);
				n->m->title = temp->m->title;
				n->right = deletion_helper(n->right, temp->m->title);
			}

		}
		n->height = max(getHeight(n->left), getHeight(n->right)) + 1;
		int b = balancing_Factor(n);
		if (b > 1)
		{
			if (Checker(n->m->title, root->left->m->title) == 1)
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
			if (Checker(n->m->title, root->right->m->title) == 2)
			{
				root = LL(root);
			}
			else
			{
				root = RL(root);
			}
		}
		return n;
	}
	Node<T>* search_helper(Node<T>* n, string title)
	{
		if (n == NULL)return NULL;
		if (n->m->title == title)return n;
		int val = Checker(title, n->m->title);
		if (val == 1)
		{
			return search_helper(n->left, title);
		}
		else if (val == 2)
		{
			return search_helper(n->right, title);
		}

	}
public:
	AVL() :root(NULL) {
	}
	~AVL() { delete root; }
	Node<T>* getRoot()
	{
		return root;
	}
	void setRoot(Node<T>* temp)
	{
		delete root;
		root = temp;
	}
	Node<T>* deletion(string title)
	{
		Node* temp = deletion_helper(root, title);
		return temp;
	}
	Node<T>* search(string title)
	{
		Node* temp = search_helper(root, title);
		return temp;
	}
	void insertt(T* p)
	{
		root = insert(root, p);
	}
	void inorder(Node<T>* p)
	{
		if (p == NULL)return;
		inorder(p->left);
		p->m->Showdisplay();
		inorder(p->right);
	}
	void display()
	{
		inorder(root);
	}
};