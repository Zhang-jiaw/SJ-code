#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
/* 添加自己需要的头文件，注意限制 */
#include "../include/class_cft.h"
using namespace std;

/* 给出各种自定义函数的实现（已给出的内容不全） */

/* 去前后空格/tab */
string config_file_tools::trim(const string& s)
{
	size_t begin = 0;
	size_t end = s.size();

	while (begin < end && (s[begin] == ' ' || s[begin] == '\t'))
		begin++;
	while (end > begin && (s[end - 1] == ' ' || s[end - 1] == '\t'))
		end--;

	return s.substr(begin, end - begin);
}

/* 大小写不敏感比较（仅ASCII字母参与大小写折叠） */
bool config_file_tools::case_equal(const string& a, const string& b)
{
	if (a.size() != b.size())
		return false;

	for (size_t i = 0; i < a.size(); i++) {
		char ca = a[i];
		char cb = b[i];

		if (ca >= 'A' && ca <= 'Z')
			ca += 'a' - 'A';
		if (cb >= 'A' && cb <= 'Z')
			cb += 'a' - 'A';
		if (ca != cb)
			return false;
	}

	return true;
}

/* 空格/tab判断（Space分隔符用） */
bool config_file_tools::is_break_char(const char ch)
{
	return ch == ' ' || ch == '\t';
}

/* 查找组，返回组下标，找不到返回-1 */
int config_file_tools::find_group(const char* const group_name, const bool group_is_case_sensitive) const
{
	if (group_name == nullptr)
		return -1;

	for (size_t i = 0; i < groups.size(); i++) {
		bool eq = group_is_case_sensitive
			? (groups[i].name == group_name)
			: case_equal(groups[i].name, group_name);
		if (eq)
			return (int)i;
	}

	return -1;
}

/* 查找项（仅匹配含分隔符的项），返回项下标，找不到返回-1 */
int config_file_tools::find_item(const int group_index, const char* const item_name, const bool item_is_case_sensitive) const
{
	if (item_name == nullptr || group_index < 0 || group_index >= (int)groups.size())
		return -1;

	const vector <config_file_tools::cfg_item_t>& items = groups[group_index].items;

	for (size_t i = 0; i < items.size(); i++) {
		if (!items[i].has_sep)
			continue;

		bool eq = item_is_case_sensitive
			? (items[i].name == item_name)
			: case_equal(items[i].name, item_name);
		if (eq)
			return (int)i;
	}

	return -1;
}

/* 打开并解析配置文件，结果存入groups */
void config_file_tools::do_read(const string& fname)
{
	ifstream in(fname.c_str(), ios::in | ios::binary);

	read_ok = false;
	groups.clear();

	if (!in.is_open())
		return;

	string line;
	int lineno = 0;
	int overlong_line = 0;
	bool overlong = false;
	int effect_count = 0;	//有效行计数
	int current_group = -1;	//当前组下标，-1表示还没有组

	while (!overlong) {
		lineno++;
		line.clear();

		char ch;
		size_t byte_count = 0;
		bool line_ended = false;

		/* 逐字节读一行，含行结束符不超过MAX_LINE字节 */
		while (in.get(ch)) {
			byte_count++;
			if (byte_count > MAX_LINE) {
				overlong = true;
				overlong_line = lineno;
				break;
			}
			if (ch == '\n') {
				line_ended = true;
				break;
			}
			line += ch;
		}

		if (overlong)
			break;

		if (line.empty() && !line_ended) {
			/* 无内容且未读到行结束符：到达文件尾或读出错 */
			if (in.eof())
				break;
			read_ok = false;
			in.close();
			return;
		}

		/* 去掉Windows格式行尾的\r */
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		/* =====行处理逻辑===== */
		/* 先截断;或#或//开始的注释 */
		size_t comment_pos = line.find_first_of(";#");
		if (comment_pos != string::npos)
			line.erase(comment_pos);

		comment_pos = line.find("//");
		if (comment_pos != string::npos)
			line.erase(comment_pos);

		/* 再去前后空格/tab */
		string effective = trim(line);
		if (effective.empty()) {
			if (!line_ended && in.eof())
				break;
			continue;
		}

		effect_count++;

		if (effective[0] == '[' && effective[effective.size() - 1] == ']') {
			/* 组名：去[]后再去前后空格/tab，为空则等价于简单配置的组名"" */
			string inner = trim(effective.substr(1, effective.size() - 2));
			string group_key = inner.empty() ? string("") : ("[" + inner + "]");

			/* 同名组（大小写不敏感）合并 */
			int found = -1;
			for (size_t i = 0; i < groups.size(); i++) {
				if (case_equal(groups[i].name, group_key)) {
					found = (int)i;
					break;
				}
			}
			if (found >= 0) {
				current_group = found;
			}
			else {
				cfg_group_t newgroup;
				newgroup.name = group_key;
				groups.push_back(newgroup);
				current_group = (int)groups.size() - 1;
			}
		}
		else {
			/* 项：找左起第一个分隔符 */
			size_t sep_pos = string::npos;

			if (item_separate_character_type == BREAK_CTYPE::Equal)
				sep_pos = effective.find('=');
			else
				sep_pos = effective.find_first_of(" \t");

			cfg_item_t newitem;
			newitem.line = effective;
			newitem.has_sep = (sep_pos != string::npos);
			if (newitem.has_sep) {
				newitem.name = trim(effective.substr(0, sep_pos));
				newitem.value = trim(effective.substr(sep_pos + 1));
			}

			/* 简单配置文件（及混合配置文件中首个组之前的内容）归入空组名"" */
			if (current_group < 0) {
				int found = -1;
				for (size_t i = 0; i < groups.size(); i++) {
					if (groups[i].name == "") {
						found = (int)i;
						break;
					}
				}
				if (found >= 0) {
					current_group = found;
				}
				else {
					cfg_group_t newgroup;
					newgroup.name = "";
					groups.push_back(newgroup);
					current_group = (int)groups.size() - 1;
				}
			}

			groups[current_group].items.push_back(newitem);
		}

		if (!line_ended) {
			/* 最后一行允许不含行结束符 */
			if (in.eof())
				break;
			read_ok = false;
			in.close();
			return;
		}
	}

	in.close();

	if (overlong) {
		read_ok = false;
		cout << "非法格式的配置文件，第 " << overlong_line << " 行超过最大长度 1024." << endl;
		return;
	}

	/* 文件全部是注释语句（无任何有效行）视为读取失败 */
	read_ok = (effect_count > 0);
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
config_file_tools::config_file_tools(const char* const _cfgname, const enum BREAK_CTYPE _ctype)
{
	cfgname = (_cfgname == nullptr) ? string("") : string(_cfgname);
	item_separate_character_type = _ctype;
	do_read(cfgname);
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
config_file_tools::config_file_tools(const string& _cfgname, const enum BREAK_CTYPE _ctype)
{
	cfgname = _cfgname;
	item_separate_character_type = _ctype;
	do_read(cfgname);
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
config_file_tools::~config_file_tools()
{
	/* 按需完成 */
}


/***************************************************************************
  函数名称：
  功    能：判断读配置文件是否成功
  输入参数：
  返 回 值：true - 成功，已读入所有的组/项
		   false - 失败，文件某行超长/文件全部是注释语句
  说    明：
***************************************************************************/
bool config_file_tools::is_read_succeeded() const
{
	return read_ok;
}

/***************************************************************************
  函数名称：
  功    能：返回配置文件中的所有组
  输入参数：vector <string>& ret : vector 中每项为一个组名
  返 回 值：读到的组的数量（简单配置文件的组数量为1，组名为"）
  说    明：
***************************************************************************/
int config_file_tools::get_all_group(vector <string>& ret)
{
	ret.clear();
	if (!read_ok)
		return 0;

	for (size_t i = 0; i < groups.size(); i++)
		ret.push_back(groups[i].name);

	return (int)ret.size();
}

/***************************************************************************
  函数名称：
  功    能：查找指定组的所有项并返回项的原始内容
  输入参数：const char* const group_name：组名
		   vector <string>& ret：vector 中每项为一个项的原始内容
		   const bool is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：项的数量，0表示空
  说    明：
***************************************************************************/
int config_file_tools::get_all_item(const char* const group_name, vector <string>& ret, const bool is_case_sensitive)
{
	ret.clear();
	if (!read_ok || group_name == nullptr)
		return 0;

	int group_index = find_group(group_name, is_case_sensitive);
	if (group_index < 0)
		return 0;

	for (size_t i = 0; i < groups[group_index].items.size(); i++)
		ret.push_back(groups[group_index].items[i].line);

	return (int)ret.size();
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
int config_file_tools::get_all_item(const string& group_name, vector <string>& ret, const bool is_case_sensitive)
{
	return this->get_all_item(group_name.c_str(), ret, is_case_sensitive);
}

/***************************************************************************
  函数名称：
  功    能：取某项的原始内容（=后的所有字符，string方式）
  输入参数：const char* const group_name
		   const char* const item_name
		   string &ret
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：
  说    明：
***************************************************************************/
int config_file_tools::item_get_raw(const char* const group_name, const char* const item_name, string& ret, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	if (!read_ok)
		return 0;

	int group_index = find_group(group_name, group_is_case_sensitive);
	if (group_index < 0)
		return 0;

	int item_index = find_item(group_index, item_name, item_is_case_sensitive);
	if (item_index < 0)
		return 0;

	ret = groups[group_index].items[item_index].value;
	return 1;
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
int config_file_tools::item_get_raw(const string& group_name, const string& item_name, string& ret, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_raw(group_name.c_str(), item_name.c_str(), ret, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：
  功    能：取某项的内容，返回类型为char型
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 该项的项名存在
		   0 - 该项的项名不存在
  说    明：
***************************************************************************/
int config_file_tools::item_get_null(const char* const group_name, const char* const item_name, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	if (!read_ok)
		return 0;

	int group_index = find_group(group_name, group_is_case_sensitive);
	if (group_index < 0)
		return 0;

	int item_index = find_item(group_index, item_name, item_is_case_sensitive);
	if (item_index < 0)
		return 0;

	return 1;
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_null(const string& group_name, const string& item_name, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_null(group_name.c_str(), item_name.c_str(), group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：
  功    能：取某项的内容，返回类型为char型
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   char& value                                ：读到的char的值（返回1时可信，返回0则不可信）
		   const char* const choice_set = nullptr     ：合法的char的集合（例如："YyNn"表示合法输入为Y/N且不分大小写，该参数有默认值nullptr，表示全部字符，即不检查）
		   const char def_value = DEFAULT_CHAR_VALUE  ：读不到/读到非法的情况下的默认值，该参数有默认值DEFAULT_CHAR_VALUE，分两种情况
															当值是   DEFAULT_CHAR_VALUE 时，返回0（值不可信）
															当值不是 DEFAULT_CHAR_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：1 - 取到正确值
			   未取到值/未取到正确值，设置了缺省值（包括设为缺省值）
		   0 - 未取到（只有为未指定默认值的情况下才会返回0）
  说    明：
***************************************************************************/
int config_file_tools::item_get_char(const char* const group_name, const char* const item_name, char& value,
						const char* const choice_set, const char def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->item_get_raw(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive) == 0)
		goto use_default;

	{
		istringstream in(raw);
		char ch;

		in >> ch;
		if (in.fail())
			goto use_default;

		/* 合法字符集合检查 */
		if (choice_set != nullptr && strchr(choice_set, ch) == nullptr)
			goto use_default;

		value = ch;
		return 1;
	}

use_default:
	if (def_value == DEFAULT_CHAR_VALUE)
		return 0;

	value = def_value;
	return 1;
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_char(const string& group_name, const string& item_name, char& value,
						const char* const choice_set, const char def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_char(group_name.c_str(), item_name.c_str(), value, choice_set, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：
  功    能：取某项的内容，返回类型为int型
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   int& value                                 ：读到的int的值（返回1时可信，返回0则不可信）
		   const int min_value = INT_MIN              : 期望数据范围的下限，默认为INT_MIN
		   const int max_value = INT_MAX              : 期望数据范围的上限，默认为INT_MAX
		   const int def_value = DEFAULT_INT_VALUE    ：读不到/读到非法的情况下的默认值，该参数有默认值 DEFAULT_INT_VALUE，分两种情况
															当值是   DEFAULT_INT_VALUE 时，返回0（值不可信）
															当值不是 DEFAULT_INT_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：
  说    明：
***************************************************************************/
int config_file_tools::item_get_int(const char* const group_name, const char* const item_name, int& value,
						const int min_value, const int max_value, const int def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->item_get_raw(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive) == 0)
		goto use_default;

	{
		istringstream in(raw);
		int v;

		in >> v;
		if (in.fail())
			goto use_default;

		if (v < min_value || v > max_value)
			goto use_default;

		value = v;
		return 1;
	}

use_default:
	if (def_value == DEFAULT_INT_VALUE)
		return 0;

	value = def_value;
	return 1;
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_int(const string& group_name, const string& item_name, int& value,
						const int min_value, const int max_value, const int def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_int(group_name.c_str(), item_name.c_str(), value, min_value, max_value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：
  功    能：取某项的内容，返回类型为double型
  输入参数：const char* const group_name                  ：组名
		   const char* const item_name                   ：项名
		   double& value                                 ：读到的int的值（返回1时可信，返回0则不可信）
		   const double min_value = __DBL_MIN__          : 期望数据范围的下限，默认为INT_MIN
		   const double max_value = __DBL_MAX__          : 期望数据范围的上限，默认为INT_MAX
		   const double def_value = DEFAULT_DOUBLE_VALUE ：读不到/读到非法的情况下的默认值，该参数有默认值DEFAULT_DOUBLE_VALUE，分两种情况
																当值是   DEFAULT_DOUBLE_VALUE 时，返回0（值不可信）
																当值不是 DEFAULT_DOUBLE_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false     : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false      : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：
  说    明：
***************************************************************************/
int config_file_tools::item_get_double(const char* const group_name, const char* const item_name, double& value,
						const double min_value, const double max_value, const double def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->item_get_raw(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive) == 0)
		goto use_default;

	{
		istringstream in(raw);
		double v;

		in >> v;
		if (in.fail())
			goto use_default;

		if (v < min_value || v > max_value)
			goto use_default;

		value = v;
		return 1;
	}

use_default:
	if (def_value == DEFAULT_DOUBLE_VALUE)
		return 0;

	value = def_value;
	return 1;
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_double(const string& group_name, const string& item_name, double& value,
						const double min_value, const double max_value, const double def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_double(group_name.c_str(), item_name.c_str(), value, min_value, max_value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：
  功    能：取某项的内容，返回类型为char * / char []型
  输入参数：const char* const group_name                  ：组名
		   const char* const item_name                   ：项名
		   char *const value                             ：读到的C方式的字符串（返回1时可信，返回0则不可信）
		   const int str_maxlen                          ：指定要读的最大长度（含尾零）
																如果<1则返回空串(不是DEFAULT_CSTRING_VALUE，虽然现在两者相同，但要考虑default值可能会改)
																如果>MAX_STRLEN 则上限为MAX_STRLEN
		   const char* const def_str                     ：读不到情况下的默认值，该参数有默认值DEFAULT_CSTRING_VALUE，分两种情况
																当值是   DEFAULT_CSTRING_VALUE 时，返回0（值不可信）
																当值不是 DEFAULT_CSTRING_VALUE 时，令value=def_value并返回1（注意，不是直接=）
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：
  说    明：1、为简化，未对\"等做转义处理，均按普通字符
		   2、含尾零的最大长度为str_maxlen，调用时要保证有足够空间
		   3、如果 str_maxlen 超过了系统预设的上限 MAX_STRLEN，则按 MAX_STRLEN 取
***************************************************************************/
int config_file_tools::item_get_cstring(const char* const group_name, const char* const item_name, char* const value,
						const int str_maxlen, const char* const def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	int maxlen = str_maxlen;

	if (maxlen > MAX_STRLEN)
		maxlen = MAX_STRLEN;

	if (maxlen < 1) {
		if (value != nullptr)
			value[0] = '\0';
		return 0;
	}

	string raw;

	if (this->item_get_raw(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive) == 0)
		goto use_default;

	{
		istringstream in(raw);
		string token;

		in >> token;
		if (in.fail())
			goto use_default;

		size_t n = token.size();
		if (n > (size_t)(maxlen - 1))
			n = (size_t)(maxlen - 1);

		memcpy(value, token.c_str(), n);
		value[n] = '\0';

		return 1;
	}

use_default:
	/* DEFAULT_CSTRING_VALUE的内容是空串，按内容判断是否为默认哨兵值 */
	if (def_value == nullptr || def_value[0] == '\0')
		return 0;

	{
		size_t n = strlen(def_value);
		if (n > (size_t)(maxlen - 1))
			n = (size_t)(maxlen - 1);

		memcpy(value, def_value, n);
		value[n] = '\0';

		return 1;
	}
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_cstring(const string& group_name, const string& item_name, char* const value,
						const int str_maxlen, const char* const def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)

{
	/* 本函数已实现 */
	return item_get_cstring(group_name.c_str(), item_name.c_str(), value, str_maxlen, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：
  功    能：取某项的内容，返回类型为 string 型
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   string &value                              ：读到的string方式的字符串（返回1时可信，返回0则不可信）
		   const string &def_value                    ：读不到情况下的默认值，该参数有默认值DEFAULT_STRING_VALUE，分两种情况
															当值是   DEFAULT_STRING_VALUE 时，返回0（值不可信）
															当值不是 DEFAULT_STRING_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：
  说    明：为简化，未对\"等做转义处理，均按普通字符
***************************************************************************/
int config_file_tools::item_get_string(const char* const group_name, const char* const item_name, string& value,
						const string& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->item_get_raw(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive) == 0)
		goto use_default;

	{
		istringstream in(raw);
		string token;

		in >> token;
		if (in.fail())
			goto use_default;

		value = token;
		return 1;
	}

use_default:
	if (def_value == DEFAULT_STRING_VALUE)
		return 0;

	value = def_value;
	return 1;
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_string(const string& group_name, const string& item_name, string& value,
						const string& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_string(group_name.c_str(), item_name.c_str(), value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

/***************************************************************************
  函数名称：
  功    能：取某项的内容，返回类型为 IPv4 地址的32bit整型（主机序）
  输入参数：const char* const group_name               ：组名
		   const char* const item_name                ：项名
		   unsigned int &value                        ：读到的IP地址，32位整型方式（返回1时可信，返回0则不可信）
		   const unsigned int &def_value              ：读不到情况下的默认值，该参数有默认值DEFAULT_IPADDR_VALUE，分两种情况
															当值是   DEFAULT_IPADDR_VALUE 时，返回0（值不可信）
															当值不是 DEFAULT_IPADDR_VALUE 时，令value=def_value并返回1
		   const bool group_is_case_sensitive = false : 组名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
		   const bool item_is_case_sensitive = false  : 项名是否大小写敏感，true-大小写敏感 / 默认false-大小写不敏感
  返 回 值：
  说    明：
***************************************************************************/
int config_file_tools::item_get_ipaddr(const char* const group_name, const char* const item_name, unsigned int& value,
						const unsigned int& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string raw;

	if (this->item_get_raw(group_name, item_name, raw, group_is_case_sensitive, item_is_case_sensitive) == 0)
		goto use_default;

	{
		unsigned int a, b, c, d;
		char dot1, dot2, dot3;
		istringstream in(raw);

		in >> a >> dot1 >> b >> dot2 >> c >> dot3 >> d;

		if (in.fail() || dot1 != '.' || dot2 != '.' || dot3 != '.')
			goto use_default;

		if (a > 255 || b > 255 || c > 255 || d > 255)
			goto use_default;

		/* 点分十进制后面不允许再有其它内容 */
		in >> ws;
		if (!in.eof())
			goto use_default;

		value = (a << 24) | (b << 16) | (c << 8) | d;
		return 1;
	}

use_default:
	if (def_value == DEFAULT_IPADDR_VALUE)
		return 0;

	value = def_value;
	return 1;
}

/***************************************************************************
  函数名称：
  功    能：组名/项目为string方式，其余同上
  输入参数：
  返 回 值：
  说    明：因为工具函数一般在程序初始化阶段被调用，不会在程序执行中被高频次调用，
		   因此这里直接套壳，会略微影响效率，但不影响整体性能（对高频次调用，此方法不适合）
***************************************************************************/
int config_file_tools::item_get_ipaddr(const string& group_name, const string& item_name, unsigned int& value,
						const unsigned int& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	/* 本函数已实现 */
	return this->item_get_ipaddr(group_name.c_str(), item_name.c_str(), value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}
