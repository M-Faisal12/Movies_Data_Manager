#pragma once
#include<iostream>
#include<fstream>
#include<sstream>
using namespace std;
template <class T>
struct Node1
{
	T data;
	Node1* next;
	Node1(T data, Node1* n)
	{
		this->data = data;
		next = n;
	}
};
template <class T>
class LinkedListStack
{
	Node1<T>* head = nullptr;
public:
	void PUSH(T data)
	{
		head = new Node1<T>(data, head);
	}
	bool is_empty()
	{
		return !head;
	}
	T POP()
	{
		if (!head) { cout << "Stack is empty !!\n"; return 0; }
		Node1<T>* temp = head;
		head = head->next;
		T a = temp->data;
		delete temp;
		return a;
	}
	T Peek()
	{
		if (!head)return 0;
		//cout <<"Value at top is :" << head->data<<endl;
		return head->data;
	}
	void Display()
	{
		if (is_empty())return;
		Node1<T>* temp = head;
		while (temp != nullptr)
		{
			cout << temp->data << "->";
			temp = temp->next;
		}
		cout << "null" << endl;
	}
};
struct Node3 {
    int data;
    Node3* next;

    Node3(int val) : data(val), next(nullptr) {}
};
class Queue {
private:
    Node3* head;
    Node3* tail;
    int count;
public:
    Queue() : head(nullptr), tail(nullptr), count(0) {}
    ~Queue()
    {
        while (!empty())
        {
            pop();
        }
    }
    void push(int value) {
        Node3* temp = new Node3(value);
        if (empty()) {
            head = temp;
            tail = temp;
        }
        else {
            tail->next = temp;
            tail = temp;
        }
        count++;
    }
    int pop() {
        if (empty()) {
            return -1;
        }
        int a = head->data;
        Node3* temp = head;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete temp;
        count--;
        return a;
    }
    bool empty() const {
        return head == nullptr;
    }
    int size() const {
        return count;
    }
};
struct MovieNode;
#include "Helpers.h"
#include "AVL.h"
#include "ActorNode.h"
#include "GenreNode.h"
#include "HashTable.h"
#include "MovieNode.h"
#include "Graph.h"