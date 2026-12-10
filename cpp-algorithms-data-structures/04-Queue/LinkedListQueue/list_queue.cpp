#include"list_queue.h"
template<typename T>
class list_queue;
template<typename T>
class node
{
	friend class list_queue<T>;
	T data;
	node<T>* next;
public:
	node(T elem) { data = elem, next = nullptr; }
};
template<typename T>
class list_queue
{
private:
	node<T>* front;
	node<T>* rear;

public:
	list_queue()
	{
		front = nullptr;
		rear = nullptr;
	}

	// Prevent shallow copying of the raw-pointer-owned nodes.
	list_queue(const list_queue&) = delete;
	list_queue& operator=(const list_queue&) = delete;

	void push(T elem)
	{
		node<T>* ptr = new node<T>(elem);
		if (isempty())
		{
			front = ptr;
			rear = ptr;
			return;
		}
		rear->next = ptr;
		rear = ptr;
	}

	bool isempty() const
	{
		return front == nullptr;
	}

	T pop()
	{
		if (isempty())
		{
			throw runtime_error("list_queue is empty!");
		}
		node<T>* temp = front;
		T tempelem = front->data;
		front = front->next;
		if (front == nullptr)
			rear = nullptr;
		delete temp;
		return tempelem;
	}

	~list_queue()
	{
		while (front != nullptr)
		{
			node<T>* temp = front;
			front = front->next;
			delete temp;
		}
		rear = nullptr;
	}
};

int main()
{
	list_queue<int>q;
	q.push(10);
	q.push(20);
	q.push(30);
	cout << q.pop() << endl;
	cout << q.pop() << endl;
	cout << q.pop() << endl;
	return 0;
}