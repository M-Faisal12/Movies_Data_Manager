#pragma once
template<class T>
struct Table
{
	T* data;
	Table* next;
	Table(T* a = 0, Table* b = 0)
	{
		data = a;
		next = b;
	}
};
template<class T>
class HashTable
{
	int table_size;
	int current_size;
	Table<T>** arr;
public:
	HashTable(int size = 15000)
	{
		current_size = 0;
		table_size = size;
		arr = new Table<T>*[table_size] {0};
	}
	Table<T>** getarr() { return arr; }
	int Converter(string a)
	{
		int temp = 0;
		for (int i = 0; i < a.length(); i++)
		{
			if ((a[i] >= 'A' && a[i] <= 'Z') || (a[i] >= 'a' && a[i] <= 'z'))
			{
				temp += a[i];
			}
		}
		return temp;
	}
	int hashFunction(string actor)
	{
		int k = Converter(actor);
		return k % table_size;
	}
	int GetIndex(string a)
	{
		int index = hashFunction(a);
		if (arr[index] == nullptr)return -1;
		Table<T>* temp = arr[index];
		do
		{
			if (temp->data->data == a)
				return index;
			temp = temp->next;
		} while (temp->next != arr[index]);
		return -1;
	}
	T* Search(string a)
	{
		int index = hashFunction(a);
		if (arr[index] == nullptr)return 0;
		Table<T>* temp = arr[index];
		do
		{
			if (temp->data->data == a)
				return temp->data;
			temp = temp->next;
		} while (temp->next != arr[index]);
		return nullptr;
	}
	void insert(T* node,string a)
	{
		int index = hashFunction(a);
		if (arr[index] == nullptr)
		{
			arr[index] = new Table<T>(node);
			arr[index]->next = arr[index];
			return;
		}
		Table<T>* temp = arr[index]->next;
		arr[index]->next = new Table<T>(node,temp);
		arr[index] = arr[index]->next;
	}
	/*~HashTable()
	{
		for (int i = 0; i < table_size; ++i)
		{
			Table<T>* head = arr[i];
			if (!head)continue;
			Table<T>* temp = arr[i]->next;
			while (temp->next != head)
			{
				Table<T>* next = temp->next;
				delete temp;
				temp = next;
			}
			delete head;
		}
		delete[] arr;
	}*/

};