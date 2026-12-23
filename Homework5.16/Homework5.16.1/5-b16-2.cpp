#include <iostream>
#include <string>
using namespace std;
#define N 10
#define FAIL 60
void input(string id[], string name[], int score[], int n) 
{
    for (int i = 0; i < n; i++) 
    {
        cout << "请输入第" << i + 1 << "个人的学号、姓名、成绩" << endl;
        cin >> id[i] >> name[i] >> score[i];
    }
}
void sortScoreAscStable(string id[], string name[], int score[], int n) 
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++) 
        {
            if (score[j] > score[j + 1])
            {
                swap(score[j], score[j + 1]);
                swap(id[j], id[j + 1]);
                swap(name[j], name[j + 1]);
            }
        }
    }
}
void printFail(string id[], string name[], int score[], int n)
{
    cout << "\n不及格名单(成绩升序):\n";
    for (int i = 0; i < n; i++)
    {
        if (score[i] < FAIL) 
        {
            cout << id[i] << " " << name[i] << " " << score[i] << endl;
        }
    }
}
int main() 
{
    string id[N];
    string name[N];
    int score[N];
    input(id, name, score, N);
    sortScoreAscStable(id, name, score, N);
    printFail(id, name, score, N);
    return 0;
}