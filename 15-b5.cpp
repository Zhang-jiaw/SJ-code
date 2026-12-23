#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <new>
using namespace std;

class TString {
private:
	char *content;		//指向字符串的指针
	int   len;			//字符串的长度，不含尾零
	//除上面的两个private数据成员外，不再允许添加任何类型的数据成员

public:
	TString(const char *s = NULL);
	~TString();
	const char *get_content() const;
	TString(const TString &other);
	TString& operator=(const TString &other);
	void set(const char *s);
	void set(const TString &other);
	int length() const;

	/* 根据需要补充其它的成员函数的定义(体外实现) */

};

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：1、构造函数体外实现，不准动
            2、严格来说，在无返回类型的构造函数中用new(nothrow)是不对的，应该try-catch-throw
***************************************************************************/
TString::TString(const char *s)
{
	if (s == NULL || strlen(s) == 0) {
		content = NULL;
		len = 0;
	}
	else {
		len = (int)strlen(s);
		content = new(nothrow) char[len + 1];
		if (content == NULL)
			exit(-1); //申请不到直接结束整个程序（严格来说这种处理不允许）
		strcpy(content, s);
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：析构函数体外实现，不准动
***************************************************************************/
TString::~TString()
{
	if (content)
		delete[] content;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：get_content()函数的体外实现，不准动
***************************************************************************/
const char *TString::get_content() const
{
	if (content == NULL)
		return "<NULL>";
	else
		return content;
}

/***************************************************************************
  函数名称：TString 拷贝构造函数
  功    能：深拷贝另一个 TString 对象
  输入参数：other - 被拷贝的对象
  返 回 值：无
  说    明：必须深拷贝，避免析构时重复释放同一块内存
***************************************************************************/
TString::TString(const TString &other)
{
	if (other.content == NULL) {
		content = NULL;
		len = 0;
	}
	else {
		len = other.len;
		content = new(nothrow) char[len + 1];
		if (content == NULL)
			exit(-1);
		strcpy(content, other.content);
	}
}

/***************************************************************************
  函数名称：operator= 赋值运算符
  功    能：深拷贝赋值，释放旧内存后复制新内容
  输入参数：other - 被赋值的对象
  返 回 值：当前对象自身引用
  说    明：处理自赋值；申请失败判空并退出
***************************************************************************/
TString& TString::operator=(const TString &other)
{
	if (this != &other) {
		if (content) {
			delete[] content;
			content = NULL;
		}
		len = 0;
		if (other.content != NULL) {
			len = other.len;
			content = new(nothrow) char[len + 1];
			if (content == NULL)
				exit(-1);
			strcpy(content, other.content);
		}
	}
	return *this;
}

/***************************************************************************
  函数名称：set(const char *)
  功    能：以 C 风格字符串改变当前对象的值
  输入参数：s - 新字符串，可为 NULL 或空串（置为 NULL）
  返 回 值：无
  说    明：先释放旧内存；new(nothrow) 申请后判空；空串按 NULL 处理
***************************************************************************/
void TString::set(const char *s)
{
	if (content) {
		delete[] content;
		content = NULL;
	}
	len = 0;

	if (s == NULL || strlen(s) == 0) {
		content = NULL;
		return;
	}

	len = (int)strlen(s);
	content = new(nothrow) char[len + 1];
	if (content == NULL)
		exit(-1);
	strcpy(content, s);
}

/***************************************************************************
  函数名称：set(const TString &)
  功    能：以另一个 TString 对象改变当前对象的值
  输入参数：other - 提供新值的对象
  返 回 值：无
  说    明：通过赋值运算符完成深拷贝；other 为空则置为 NULL
***************************************************************************/
void TString::set(const TString &other)
{
	*this = other;
}

/***************************************************************************
  函数名称：length
  功    能：取得当前字符串内容的长度（不含结束符）
  输入参数：无
  返 回 值：字符串长度；对象为 NULL 时返回 0
  说    明：const 成员函数，不修改对象状态
***************************************************************************/
int TString::length() const
{
	return len;
}


/* 在此给出其它成员函数的体外实现部分 */

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：main函数不准动
***************************************************************************/
int main()
{
	if (1) {
		TString s1;                  //s1为NULL
		TString s2("teststr2");      //s2为"teststr2"
		TString s3 = "teststr3";       //s3为"teststr3"
		TString s4 = NULL;             //s4为NULL
		TString s5 = "";               //s5为NULL

		cout << "定义对象并初始化测试(NULL及字符串常量初始化)" << endl;

		cout << "s1应该是<NULL>，  实际输出：" << s1.get_content() << endl;
		cout << "s2应该是teststr2，实际输出：" << s2.get_content() << endl;
		cout << "s3应该是teststr3，实际输出：" << s3.get_content() << endl;
		cout << "s4应该是<NULL>，  实际输出：" << s4.get_content() << endl;
		cout << "s5应该是<NULL>，  实际输出：" << s5.get_content() << endl;

		cout << endl << "任意键继续..." << endl;
		getchar();
		}

	if (1) {
		TString s0   = "teststr1";
		const char *str1 = "teststr2";
		const char  str2[] = "teststr3";
		const char *str3 = NULL;
		const char  str4[] = "";
		TString s1 = s0, s2 = str1, s3 = str2, s4 = str3, s5 = str4;

		cout << "定义对象并初始化测试(TString对象及字符指针、字符数组)" << endl;

		cout << "s1应该是teststr1，实际输出：" << s1.get_content() << endl;
		cout << "s2应该是teststr2，实际输出：" << s2.get_content() << endl;
		cout << "s3应该是teststr3，实际输出：" << s3.get_content() << endl;
		cout << "s4应该是<NULL>，  实际输出：" << s4.get_content() << endl;
		cout << "s5应该是<NULL>，  实际输出：" << s5.get_content() << endl;

		cout << endl << "任意键继续..." << endl;
		getchar();
		}

	if (1) {
		TString s0     = "hello";
		char    str1[] = "tong\0\0\0\0";
		const char   *str2 = "ji";
		const char   *str3 = NULL;
		const char   *str4 = "";

		cout << "通过set函数将字符串赋值给对象的测试" << endl;

		cout << "s0应为hello， 实际输出：" << s0.get_content() << endl;

		s0.set(str1);
		cout << "s0应为tong，  实际输出：" << s0.get_content() << endl;

		s0.set(str2);
		cout << "s0应为ji，    实际输出：" << s0.get_content() << endl;

		s0.set(str3);
		cout << "s0应为<NULL>，实际输出：" << s0.get_content() << endl;

		s0.set(str4);
		cout << "s0应为<NULL>，实际输出：" << s0.get_content() << endl;

		s0.set(strcat(str1, str2));
		cout << "s0应为tongji，实际输出：" << s0.get_content() << endl;

		s0.set(strcpy(str1, str2));
		cout << "s0应为ji，    实际输出：" << s0.get_content() << endl;

		cout << endl << "任意键继续..." << endl;
		getchar();
		}

	if (1) {
		TString s0 = "hello";
		TString s1 = "tongji";
		TString s2;
		TString s3(s2);

		cout << "通过set函数将一个对象的字符串赋值给另一个对象的测试" << endl;

		cout << "s0应为hello， 实际输出：" << s0.get_content() << endl;

		s0.set(s1);
		cout << "s0应为tongji，实际输出：" << s0.get_content() << endl;

		s0.set(s2);
		cout << "s0应为<NULL>，实际输出：" << s0.get_content() << endl;

		s0.set(s3);
		cout << "s0应为<NULL>，实际输出：" << s0.get_content() << endl;

		cout << endl << "任意键继续..." << endl;
		getchar();
		}

	if (1) {
		TString s1 = "hello";
		TString s2;
		char str1[] = "tong\0\0\0\0";
		const char *str2 = "ji";

		cout << "求长度测试(length()函数)" << endl;

		cout << "s1为hello， 长度应为5，实际：" << s1.length() << endl;
		cout << "s2为<NULL>，长度应为0，实际：" << s2.length() << endl;

		s2.set(strcat(str1, str2));
		cout << "s2为tongji，长度应为6，实际：" << s2.length() << endl;

		cout << endl << "任意键继续..." << endl;
		getchar();
		}

	return 0;
}

