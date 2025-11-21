#include <iostream>
#include "my_structures.h"

int main() {
	Queue<int> q;
	q.push(10);
	q.push(20);
	q.push(30);
	while (!q.empty()) {
		std::cout << q.front() << " ";
		q.pop();
	}
	std::cout << "\n";


	Quack<std::string> dq;
	dq.push_back("middle");
	dq.push_front("front");
	dq.push_back("back");

	std::cout << dq.front() << " ... " << dq.back() << "\n";

	dq.pop_front();
	std::cout << dq.front() << "\n";

	return 0;
}