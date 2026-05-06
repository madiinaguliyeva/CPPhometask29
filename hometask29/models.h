#pragma once
#include <iostream>

using namespace std;

class Worker {
	static int staticId;
public:
	int id;
	char name[20];
	char surname[20];
	int age;
	int pageCount;
	Worker(const char* n, const char* s, int a, int p) {
		id = ++staticId;

		int i = 0;
		while (n[i] != '\0') {
			name[i] = n[i];
			i++;
		}
		name[i] = '\0';
		int j = 0;
		while (s[j] != '\0') {
			surname[j] = s[j];
			j++;
		}
		surname[j] = '\0';
		age = a;
		pageCount = p;
	}
	Worker() { id = 0; }
};

template <typename T, int MAX = 10>
class SimpleQueue {
	T _container[MAX]{};
	int _front = -1;
	int _rear = -1;
public:
	SimpleQueue() = default;
	void enQueue(T element) {
		if (isFull()) throw "Queue overflow";
		if (isEmpty()) _front = 0;
		_container[++_rear] = element;
	}
	void deQueue() {
		if (isEmpty()) throw "Queue underflow";
		_front++;
		if (_front > _rear) {
			_front = -1;
			_rear = -1;
		}
	}
	T peek()const {
		if (isEmpty()) throw "Queue is empty";
		return _container[_front];
	}
	int size() const {
		if (_front == -1) return 0;
		return _rear - _front + 1;
	}
	bool isEmpty()const { return size() == 0; }
	bool isFull()const { return size() == MAX; }
};

class Printer {
	SimpleQueue<Worker, 10> workerQueue;
public:
	void request(Worker w) {
		try {
			workerQueue.enQueue(w);
		}
		catch (const char* ex) {
			cout << "XETA:" << ex << endl;
		}
	}
	void start() {
		while (!workerQueue.isEmpty()) {
			Worker current = workerQueue.peek();
			cout << "Worker ID:" << current.id << "|" << current.pageCount << " pages" << endl;
			for (int i = 1; i <= current.pageCount; i++) {
				cout << "Printing page " << i << "..." << endl;
			}
			cout << "***************" << endl;
			workerQueue.deQueue();
		}
	}
};