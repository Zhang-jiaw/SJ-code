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
  说    明：成绩按行存放在二维数组中，每行存放一个学生的5门课成绩
***************************************************************************/
void average(int (*score)[SCORE_NUM])
{
	int (*p)[SCORE_NUM];
	int *q;
	double sum;

	sum = 0;
	for (p = score; p < score + STUDENT_NUM; p++)
	{
		q = *p;
		sum += *q;
	}
	cout << "第1门课平均分：" << sum / STUDENT_NUM << endl << endl;
}

/***************************************************************************
  函数名称：fail
  功    能：找出有两门以上课程不及格的学生
  输入参数：score 指向二维数组每行的行指针
  返 回 值：无
  说    明：输出学号、每门课程成绩及平均成绩
***************************************************************************/
void fail(int (*score)[SCORE_NUM])
{
	int (*p)[SCORE_NUM];
	int *q;
	int count;
	int sum;

	cout << "2门以上不及格的学生：" << endl;
	for (p = score; p < score + STUDENT_NUM; p++)
	{
		count = 0;
		sum = 0;
		for (q = *p; q < *p + SCORE_NUM; q++)
		{
			if (*q < 60)
				count++;
			sum += *q;
		}
		if (count >= 2)
		{
			cout << "No：" << p - score + 1;
			for (q = *p; q < *p + SCORE_NUM; q++)
				cout << " " << *q;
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
  说    明：输出学号、每门课程成绩及平均成绩
***************************************************************************/
void good(int (*score)[SCORE_NUM])
{
	int (*p)[SCORE_NUM];
	int *q;
	int allPass;
	int sum;

	cout << "平均90以上或全部85以上的学生：" << endl;
	for (p = score; p < score + STUDENT_NUM; p++)
	{
		allPass = 1;
		sum = 0;
		for (q = *p; q < *p + SCORE_NUM; q++)
		{
			if (*q < 85)
				allPass = 0;
			sum += *q;
		}
		if ((double)sum / SCORE_NUM >= 90 || allPass)
		{
			cout << "No：" << p - score + 1;
			for (q = *p; q < *p + SCORE_NUM; q++)
				cout << " " << *q;
			cout << " 平均：" << (double)sum / SCORE_NUM << endl;
		}
	}
}

/***************************************************************************
  函数名称：main
  功    能：成绩预置，依次输出初始信息及三类统计结果
  输入参数：无
  返 回 值：int
  说    明：4行5列，每行存放一个学生的5门课成绩
***************************************************************************/
int main()
{
	int a[STUDENT_NUM][SCORE_NUM] = {
		{91, 81, 71, 61, 51},	//第1个学生的1-5门课成绩
		{92, 82, 72, 32, 52},	//第2个学生的1-5门课成绩
		{93, 83, 99, 80, 95},	//第3个学生的1-5门课成绩
		{97, 85, 87, 91, 88} };	//第4个学生的1-5门课成绩
	int (*p)[SCORE_NUM];
	int *q;

	cout << "初始信息：" << endl;
	for (p = a; p < a + STUDENT_NUM; p++)
	{
		cout << "No." << p - a + 1 << "的1-5门课成绩：";
		for (q = *p; q < *p + SCORE_NUM; q++)
			cout << *q << " ";
		cout << endl;
	}
	cout << endl;

	average(a);
	fail(a);
	good(a);

	return 0;
}
