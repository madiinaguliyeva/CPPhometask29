#include "models.h"

int Worker::staticId = 0;

int main() {
	Printer kserks;
	Worker w1("Q", "Medine", 25, 2);
	Worker w2("E", "Fidan", 30, 3);
	Worker w3("E", "Melek", 19, 1);
	kserks.request(w1);
	kserks.request(w2);
	kserks.request(w3);
	kserks.start();

	return 0;
}