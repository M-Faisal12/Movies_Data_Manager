#pragma once
struct Edge
{
	int to;
	int w;
	Edge* next;
	Edge(int t=0,Edge* ed=0)
	{
		to = t;
		next = ed;
		w = 1;
	}
};
class Graph
{
	HashTable<MovieNode> graph;
	LinkedListStack<MovieNode*> track;
	Edge** edges;
	int index;
	void Connect(MovieNode* mov, Node<MovieNode>* mov1)
	{
		if (mov1 == nullptr)return;
		if (mov->data != mov1->m->data)
		{
			int index1 = graph.GetIndex(mov1->m->data);
			if (index1 != -1)
			{
				if (edges[index]==nullptr)
					edges[index] = new Edge(index1);
				else
				{
					Edge* temp1 = edges[index];
					bool Flag = 0;
					while (temp1)
					{
						if (temp1->to == index1)
						{
							Flag = 1;
							temp1->w++;
							break;
						}
						temp1 = temp1->next;
					}
					if (!Flag)
					{
						Edge* temp = new Edge(index1, edges[index]);
						edges[index] = temp;
					}
				}
			}
		}
		Connect(mov, mov1->left);
		Connect(mov, mov1->right);
	}
	void Rec(bool* visited,int u, LinkedListStack<int>& stack)
	{
		if (edges[u] == nullptr)return;
		Edge* temp1 = edges[u];
		while (temp1)
		{
			if (!visited[temp1->to])
			{
				stack.PUSH(temp1->to);
				visited[temp1->to] = true;
				Rec(visited, temp1->to, stack);
			}
			temp1 = temp1->next;
		}

	}
	void bfs(int end,Queue& q,bool* visited,int* parent,bool& found) 
	{
		if (found || q.empty()) {
			return;
		}
		int u = q.pop();
		if (u == end) {
			found = true;
			return;
		}
		Edge* temp = edges[u];
		while (temp) {
			int v = temp->to;
			if (!visited[v]) {
				visited[v] = true;
				parent[v] = u;
				q.push(v);
			}
			temp = temp->next;
		}
		bfs(end, q, visited, parent, found);
	}
	int V;
public:
	Graph():graph(5000)
	{
		edges = new Edge * [5000] {0};
		index = 0;
		V = 5000;
	}
	void ShortestPath(string a, string b)
	{
		int start = graph.GetIndex(a);
		int end = graph.GetIndex(b);

		if (start == -1 || end == -1) {
			cout << "Movie not found" << endl;
			return;
		}
		int* parent = new int[V];
		for (int i = 0; i < V; i++)
			parent[i] = -1;
		bool* visited = new bool[V] {0};
		Queue q;
		bool found = false;
		q.push(start);
		visited[start] = true;

		bfs(end, q, visited, parent, found);
		if (found) 
		{
			cout << "Shortest Path found." << endl;
			int length = 0;
			int index1 = end;
			while (index1 > 0) 
			{
				length++;
				index1 = parent[index1];
			}
			int* Path = new int[length];
			index1 = end;
			int i = length - 1;
			while (index1 != -1) 
			{
				Path[i--] = index1;
				index1 = parent[index1];
			}
			cout << "Path: ";
			Table<MovieNode>** data = graph.getarr();
			for (i = 0; i < length; ++i) 
			{
				if (data[Path[i]])
				{
					cout << data[Path[i]]->data->data;
					if (i < length - 1)
						cout << "  --->  ";
					else
						cout << "";
				}
			}
			cout << endl;
			delete[] Path;
		}
		else {
			cout << "No path exists between " << a << " and " << b << endl;
		}
		delete[] parent;
		delete[] visited;
	}
	void InsertNode(MovieNode* a)
	{
		if (!graph.Search(a->data))
		{
			graph.insert(a, a->data);
			track.PUSH(a);
		}
	}
	void Recommend(string a)
	{
		index = graph.GetIndex(a);
		if (index == -1) { cout << "NOt FOUND"; return; }
		LinkedListStack<int> recom;
		bool* visited =new bool[5000]{ 0 };
		visited[index] = true;
		Rec(visited,index,recom);
		delete[] visited;
		Table<MovieNode>** data = graph.getarr();
		while (!recom.is_empty())
		{
			index = recom.POP();
			cout << data[index]->data->data << "      "<< endl;
		}
	}
	void AddEdges()
	{
		while (!track.is_empty())
		{
			MovieNode* temp = track.POP();
			{
				ActorNode* temp1 = temp->actors->gettail();
				do
				{
					Node<MovieNode>* temp2 = temp1->movies->getRoot();
					index = graph.GetIndex(temp->data);
					if (index != -1)
					{
						Connect(temp, temp2);
					}
					temp1 = temp1->next;
				} while (temp1 != temp->actors->gettail());
			}
			{
				GenreNode* temp1 = temp->genre->gettail();
				do
				{
					Node<MovieNode>* temp2 = temp1->movies->getRoot();
					index = graph.GetIndex(temp->data);
					if (index != -1)
					{
						Connect(temp, temp2);
					}
					temp1 = temp1->next;
				} while (temp1 != temp->genre->gettail());
			}
		}
	}
	//~Graph()
	//{
//		delete[] edges;
	//}
};