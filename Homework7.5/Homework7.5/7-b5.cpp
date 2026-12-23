#include <iostream>
#include <cstring>
#include "read_stulist.h"
using namespace std;

#define MAX_FILENAME_LEN		512

class stu_merge {
private:
	int  stu_no;
	char stu_name[MAX_NAME_LEN];
	friend class stu_list;
};

class stu_list {
private:
	static student list_round_1[MAX_STU_NUM];
	static student list_round_2[MAX_STU_NUM];
	static stu_merge list_merge[MAX_STU_NUM];

	int list_num_1;
	int list_num_2;
	int list_merge_num;

	bool isExist(int no) const;
	void mergeAndSort();
	int getMaxNameLen() const;

public:
	stu_list();
	int read(const char* filename, const int round);
	int print(const char* prompt = NULL);
};

student stu_list::list_round_1[MAX_STU_NUM] = {};
student stu_list::list_round_2[MAX_STU_NUM] = {};
stu_merge stu_list::list_merge[MAX_STU_NUM] = {};

stu_list::stu_list()
{
	list_num_1 = 0;
	list_num_2 = 0;
	list_merge_num = 0;
	memset(list_round_1, 0, sizeof(list_round_1));
	memset(list_round_2, 0, sizeof(list_round_2));
	memset(list_merge, 0, sizeof(list_merge));
}

bool stu_list::isExist(int no) const
{
	for (int i = 0; i < list_merge_num; ++i)
	{
		if (list_merge[i].stu_no == no)
		{
			return true;
		}
	}
	return false;
}

void stu_list::mergeAndSort()
{
	list_merge_num = 0;

	for (int i = 0; i < list_num_1; ++i)
	{
		int no = list_round_1[i].no;
		if (!isExist(no))
		{
			list_merge[list_merge_num].stu_no = no;
			strcpy_s(list_merge[list_merge_num].stu_name, MAX_NAME_LEN, list_round_1[i].name);
			list_merge_num++;
		}
	}

	for (int i = 0; i < list_num_2; ++i)
	{
		int no = list_round_2[i].no;
		if (!isExist(no))
		{
			list_merge[list_merge_num].stu_no = no;
			strcpy_s(list_merge[list_merge_num].stu_name, MAX_NAME_LEN, list_round_2[i].name);
			list_merge_num++;
		}
	}

	for (int i = 0; i < list_merge_num - 1; ++i)
	{
		for (int j = 0; j < list_merge_num - 1 - i; ++j)
		{
			if (list_merge[j].stu_no > list_merge[j + 1].stu_no)
			{
				stu_merge temp = list_merge[j];
				list_merge[j] = list_merge[j + 1];
				list_merge[j + 1] = temp;
			}
		}
	}
}

int stu_list::getMaxNameLen() const
{
	int max_len = 0;
	for (int i = 0; i < list_merge_num; ++i)
	{
		int len = (int)strlen(list_merge[i].stu_name);
		if (len > max_len)
		{
			max_len = len;
		}
	}
	return max_len;
}

int stu_list::read(const char* filename, const int round)
{
	int ret = 0;
	switch (round)
	{
	case 1:
		list_num_1 = read_stulist(filename, list_round_1, MAX_STU_NUM);
		if (list_num_1 > 0)
			print_stulist("第一轮选课名单：", list_round_1, list_num_1);
		else
			ret = -1;
		break;
	case 2:
		list_num_2 = read_stulist(filename, list_round_2, MAX_STU_NUM);
		if (list_num_2 > 0)
			print_stulist("第二轮选课名单：", list_round_2, list_num_2);
		else
			ret = -1;
		break;
	default:
		ret = -1;
		break;
	}
	return ret;
}

int stu_list::print(const char* prompt)
{
	mergeAndSort();

	if (prompt != NULL)
	{
		cout << prompt << endl;
	}

	int max_name_len = getMaxNameLen();

	for (int i = 0; i < list_merge_num; ++i)
	{
		cout << " ";
		printf("%-4d", i + 1);
		cout << "  ";
		printf("%-7d", list_merge[i].stu_no);
		cout << "  ";
		printf("%-*s", max_name_len, list_merge[i].stu_name);
		cout << " " << endl;
	}

	return 0;
}

int main(int argc, char** argv)
{
	char file1[MAX_FILENAME_LEN], file2[MAX_FILENAME_LEN];

	cout << "请输入前一轮选课的数据文件 : ";
	gets_s(file1);

	cout << "请输入后一轮选课的数据文件 : ";
	gets_s(file2);

	stu_list list;

	if (list.read(file1, 1) < 0)
		return -1;
	if (list.read(file2, 2) < 0)
		return -1;

	list.print("最终选课名单");

	return 0;
}