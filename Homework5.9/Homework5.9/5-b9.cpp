#include <iostream>
#include <limits> 
using namespace std;
const int N = 9;
int inputValidNumber() 
{
    int num;
    while (true)
    {
        cin >> num;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入无效，请重新输入1-9之间的数字：";
        }
        else if (num < 1 || num > 9)
        {
            cout << "数字不在1-9范围内，继续读取下一个数字...\n";
            return num;
        }
        else {
            return num;
        }
    }
}
bool checkRow(int matrix[N][N]) 
{
    for (int i = 0; i < N; ++i)
    {
        bool used[N + 1] = { false }; 
        for (int j = 0; j < N; ++j)
        {
            int num = matrix[i][j];
            if (used[num]) {
                return false;
            }
            used[num] = true;
        }
    }
    return true;
}
bool checkCol(int matrix[N][N])
{
    for (int j = 0; j < N; ++j)
    {
        bool used[N + 1] = { false };
        for (int i = 0; i < N; ++i) 
        {
            int num = matrix[i][j];
            if (used[num]) 
            {
                return false;
            }
            used[num] = true;
        }
    }
    return true;
}
bool checkSubGrid(int matrix[N][N]) 
{
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j) 
        {
            bool used[N + 1] = { false };
            for (int k = 0; k < 3; ++k) 
            {
                for (int l = 0; l < 3; ++l) 
                {
                    int row = i * 3 + k;
                    int col = j * 3 + l;
                    int num = matrix[row][col];
                    if (used[num]) 
                    {
                        return false;
                    }
                    used[num] = true;
                }
            }
        }
    }
    return true;
}
int main() 
{
    int matrix[N][N];
    cout << "请输入9*9的矩阵，值为1-9之间\n";
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < N; ++j) 
        {
            matrix[i][j] = inputValidNumber();
        }
    }
    for (int i = 0; i < N; ++i) 
    {
        for (int j = 0; j < N; ++j)
        {
            cout << matrix[i][j] << " ";
            if ((j + 1) % 3 == 0 && j != N - 1) 
            {
                cout << "| ";
            }
        }
        cout << endl;
        if ((i + 1) % 3 == 0 && i != N - 1) {
            cout << "------+-------+------\n";
        }
    }
    bool isValid = checkRow(matrix) && checkCol(matrix) && checkSubGrid(matrix);

    if (isValid) 
    {
        cout << "是数独的解" << endl;
    }
    else {
        cout << "不是数独的解" << endl;
    }
    return 0;
}