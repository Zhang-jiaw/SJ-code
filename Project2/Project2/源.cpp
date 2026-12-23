//Paste your code here
//NOTE: If you use java, your Main class must be named solution
#include <iostream>
using namespace std;

/* 你可以在本地完成类Solution后提交仅包含类定义的代码 */
/* 以下是你需要提交的代码 */
int s;
class Solution {
public:
    int solve(int a, int b) {
        s = a + b;
        return s;
    }
};
/*************************/

int main() {
    int a, b;
    cin >> a >> b;
    Solution s;
    cout << s.slove(a, b) << endl;
    return 0;
}