#include <iostream>
using namespace std;
int main()
{
	const char *month[] = {"", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
	int m;
	cout << "ÇëÊäÈëÔÂ·Ý(1-12)" << endl;
	cin >> m;
	if (cin && m >= 1 && m <= 12)
		cout << *(month + m) << endl;
	else
		cout << "Invalid" << endl;
	return 0;
}
