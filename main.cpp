#include <iostream>
#include "ArrayList.h"

using namespace std;

int main() {
	ArrayList<string> stringArrayList;
	cout << stringArrayList.IsEmpty() << endl;

	stringArrayList.Append("one");
	stringArrayList.Append("two");
	stringArrayList.Append("three");
	stringArrayList.Append("four");
	stringArrayList.Print();

	stringArrayList.Insert(0, "zero");
	stringArrayList.Print();

	return 0;
}
