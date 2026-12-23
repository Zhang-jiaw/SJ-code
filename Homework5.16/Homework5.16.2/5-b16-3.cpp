#include <iostream>
#include <string>
using namespace std;
#define N 10
void input(string id[], string name[], int score[], int n) 
{
    for (int i = 0; i < n; i++) 
    {
        cout << "请输入第" << i + 1 << "个人的学号、姓名、成绩" << endl;
        cin >> id[i] >> name[i] >> score[i];
    }
}
void sortIdAsc(string id[], string name[], int score[], int n)
{
    for (int i = 0; i < n - 1; i++) 
    {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) 
        {
            if (id[j] < id[minIdx])
                minIdx = j;
        }
        if (minIdx != i) 
        {
            swap(id[i], id[minIdx]);
            swap(name[i], name[minIdx]);
            swap(score[i], score[minIdx]);
        }
    }
}
void printAll(string id[], string name[], int score[], int n) 
{
    cout << "\n全部学生(学号升序):\n";
    for (int i = 0; i < n; i++) 
    {
        cout << id[i] << " " << name[i] << " " << score[i] << endl;
    }
}
int main()
{
    string id[N];
    string name[N];
    int score[N];
    input(id, name, score, N);
    sortIdAsc(id, name, score, N);
    printAll(id, name, score, N);
    return 0;
}