#include <iostream>
using namespace std;
int peaches(int days)
{
	return (days + 1) * 2;
}
int main()
{
	int days;
	cout << "请输入第几天的桃子数为1" << endl;
	cin >> days;		
	cout << "第1天买的桃子数量=" << peaches(days) << endl;
	return 0;
}

