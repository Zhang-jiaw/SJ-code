#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main()
{
    int scores[1000];
    int n = 0;
    int score;
    int i;
    cout << "请输入成绩（最多1000个），负数结束输入" << endl;
    while (n < 1000)
    {
        cin >> score;
        if (score < 0)
            break;
        if (score >= 0 && score <= 100)
        {
            scores[n++] = score;
        }
    }
    if (n == 0)
    {
        cout << "无有效输入" << endl;
        return 0;
    }
    cout << "输入的数组为：" << endl;
    for (i = 0; i < n; i++)
    {
        cout << scores[i] << " ";
        if ((i + 1) % 10 == 0)
            cout << endl;
    
    if (n % 10 != 0)
        cout << endl;
    int sorted[1000];
    for (i = 0; i < n; i++)
    {
        sorted[i] = scores[i];
    }
    for (i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (sorted[j] < sorted[j + 1])
            {
                int temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    int rank[1000];
    rank[0] = 1;
    for (i = 1; i < n; i++)
    {
        if (sorted[i] == sorted[i - 1])
        {
            rank[i] = rank[i - 1];
        }
        else
        {
            rank[i] = i + 1;
        }
    }
    cout << "分数与名次的对应关系为：" << endl;
    for (i = 0; i < n; i++)
    {
        cout << sorted[i] << " " << rank[i] << endl;
    }
    return 0;
}