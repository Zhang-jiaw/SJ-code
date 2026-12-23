#include <iostream>
#include <iomanip>
#include <Windows.h>
using namespace std;
int fibonacci(int n)
{
	if (n == 1 || n == 2)
		return 1;
	else
		return fibonacci(n - 1) + fibonacci(n - 2);
}
int main()
{
	int n, f;
	cout << "请输入Fibonacci数列的项数[1-46]" << endl;
	cin >> n;
	LARGE_INTEGER tick, begin, end;
	QueryPerformanceFrequency(&tick);	
	QueryPerformanceCounter(&begin);	
	f = fibonacci(n);
	cout << "Fibonacci数列第" << n << "项的值 : " << f << endl;
	QueryPerformanceCounter(&end);
	cout << "计数器频率 : " << tick.QuadPart << "Hz" << endl;
	cout << "计数器计数 : " << end.QuadPart - begin.QuadPart << endl;
	cout << setiosflags(ios::fixed) << setprecision(6) << double(end.QuadPart - begin.QuadPart) / tick.QuadPart << "秒" << endl;
	return 0;
}
