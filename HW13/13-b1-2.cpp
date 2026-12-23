#include <iostream>
#include <iomanip>
using namespace std;

#define STUDENT_NUM	4
#define SCORE_NUM	5

/* --- 以下函数均以指针形式完成，全部直接输出 --- */

/***************************************************************************
  函数名称：average
  功    能：求第一门课的平均分
  输入参数：score 指向二维数组每行的行指针
  返 回 值：无
  说    明：成绩按行存放在二维数组中，每行存放一门课程4个学生的成绩，
            第一门课即第0行
***************************************************************************/
void average(int (*score)[STUDENT_NUM])
{
	int *q;
	double sum;

	sum = 0;
	for (q = *score; q < *score + STUDENT_NUM; q++)
		sum += *q;
	cout << "第1门课平均分：" << sum / STUDENT_NUM << endl << endl;
}

/***************************************************************************
  函数名称：fail
  功    能：找出有两门以上课程不及格的学生
  输入参数：score 指向二维数组每行的行指针
  返 回 值：无
  说    明：按列遍历学生，输出学号、每门课程成绩及平均成绩
***************************************************************************/
void fail(int (*score)[STUDENT_NUM])
{
	int (*p)[STUDENT_NUM];
	int *q;
	int i;
	int count;
	int sum;

	cout << "2门以上不及格的学生：" << endl;
	for (i = 0; i < STUDENT_NUM; i++)
	{
		count = 0;
		sum = 0;
		for (p = score; p < score + SCORE_NUM; p++)
		{
			q = *p + i;
			if (*q < 60)
				count++;
			sum += *q;
		}
		if (count >= 2)
		{
			cout << "No：" << i + 1;
			for (p = score; p < score + SCORE_NUM; p++)
				cout << " " << *(*p + i);
			cout << " 平均：" << (double)sum / SCORE_NUM << endl;
		}
	}
	cout << endl;
}

/***************************************************************************
  函数名称：good
  功    能：找出平均成绩90以上或者全部课程成绩85以上的学生
  输入参数：score 指向二维数组每行的行指针
  返 回 值：无
  说    明：按列遍历学生，输出学号、每门课程成绩及平均成绩
***************************************************************************/
void good(int (*score)[STUDENT_NUM])
{
	int (*p)[STUDENT_NUM];
	int *q;
	int i;
	int allPass;
	int sum;

	cout << "平均90以上或全部85以上的学生：" << endl;
	for (i = 0; i < STUDENT_NUM; i++)
	{
		allPass = 1;
		sum = 0;
		for (p = score; p < score + SCORE_NUM; p++)
		{
			q = *p + i;
			if (*q < 85)
				allPass = 0;
			sum += *q;
		}
		if ((double)sum / SCORE_NUM >= 90 || allPass)
		{
			cout << "No：" << i + 1;
			for (p = score; p < score + SCORE_NUM; p++)
				cout << " " << *(*p + i);
			cout << " 平均：" << (double)sum / SCORE_NUM << endl;
		}
	}
}

/***************************************************************************
  函数名称：main
  功    能：成绩预置，依次输出初始信息及三类统计结果
  输入参数：无
  返 回 值：int
  说    明：5行4列，每行存放一门课程4个学生的成绩
***************************************************************************/
int main()
{
	int a[SCORE_NUM][STUDENT_NUM] = {
		{91, 92, 93, 97},	//第1-4个学生的第1门课成绩
		{81, 82, 83, 85},	//第1-4个学生的第2门课成绩
		{71, 72, 99, 87},	//第1-4个学生的第3门课成绩
		{61, 32, 80, 91},	//第1-4个学生的第4门课成绩
		{51, 52, 95, 88} };	//第1-4个学生的第5门课成绩
	int (*p)[STUDENT_NUM];
	int *q;

	cout << "初始信息：" << endl;
	for (p = a; p < a + SCORE_NUM; p++)
	{
		cout << "No.1-4学生的第" << p - a + 1 << "门课的成绩：";
		for (q = *p; q < *p + STUDENT_NUM; q++)
			cout << *q << " ";
		cout << endl;
	}
	cout << endl;

	average(a);
	fail(a);
	good(a);

	return 0;
}
