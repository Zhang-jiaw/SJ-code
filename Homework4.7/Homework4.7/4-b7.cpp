#include <iostream>
using namespace std;
void convert(int n)
{
	(n != 0) && (convert(n / 10),
	cout << char((n % 10 < 0 ? -(n % 10) : n % 10) + '0') << " ");
}
int main()
{
	int n;
	cout << "请输入一个整数" << endl;
	cin >> n; 
	convert(n);
	cout << endl;
	return 0;
}
