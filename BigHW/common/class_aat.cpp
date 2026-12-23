#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <cstring>
/* 添加自己需要的头文件，注意限制 */
#include "../include/class_aat.h"
using namespace std;

/* ================================ 内部辅助函数 ================================ */

/* string 转 int，成功返回true */
static bool aat_str_to_int(const string& s, int& v)
{
	istringstream in(s);
	in >> v;
	return !in.fail();
}

/* string 转 double，成功返回true */
static bool aat_str_to_double(const string& s, double& v)
{
	istringstream in(s);
	in >> v;
	return !in.fail();
}

/* string 转 IPv4 地址，点分四段且每段0..255，成功返回true */
static bool aat_str_to_ipaddr(const string& s, u_int& v)
{
	unsigned int a, b, c, d;
	char dot1, dot2, dot3;
	istringstream in(s);

	in >> a >> dot1 >> b >> dot2 >> c >> dot3 >> d;
	if (in.fail() || dot1 != '.' || dot2 != '.' || dot3 != '.')
		return false;
	if (a > 255 || b > 255 || c > 255 || d > 255)
		return false;

	/* 点分十进制后面不允许再有其它内容 */
	in >> ws;
	if (!in.eof())
		return false;

	v = (a << 24) | (b << 16) | (c << 8) | d;
	return true;
}

/* IPv4 地址转点分十进制字符串 */
static string aat_ipaddr_to_str(const u_int v)
{
	ostringstream out;
	out << ((v >> 24) & 0xFF) << '.'
		<< ((v >> 16) & 0xFF) << '.'
		<< ((v >> 8) & 0xFF) << '.'
		<< (v & 0xFF);
	return out.str();
}

/* ================================ 构造函数 ================================ */

/***************************************************************************
  函数名称：
  功    能：默认构造函数，无参数，作为参数表的结束标记
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
args_analyse_tools::args_analyse_tools()
{
	args_name = "";
	extargs_type = ST_EXTARGS_TYPE::null;
	extargs_num = 0;

	extargs_bool_default = false;

	extargs_int_default = 0;
	extargs_int_min = 0;
	extargs_int_max = 0;
	extargs_int_set = nullptr;

	extargs_double_default = 0.0;
	extargs_double_min = 0.0;
	extargs_double_max = 0.0;
	extargs_double_set = nullptr;

	extargs_string_default = "";
	extargs_string_set = nullptr;

	extargs_ipaddr_default = 0;

	args_existed = 0;
	extargs_int_value = 0;
	extargs_double_value = 0.0;
	extargs_string_value = "";
	extargs_ipaddr_value = 0;

	memset(pad, 0, sizeof(pad));
}

/***************************************************************************
  函数名称：
  功    能：boolean型额外参数的构造函数
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* arg_name, const enum ST_EXTARGS_TYPE type, const int ext_num, const bool def)
{
	args_name = (arg_name == nullptr) ? "" : arg_name;
	extargs_type = type;
	extargs_num = ext_num;

	extargs_bool_default = def;

	extargs_int_default = 0;
	extargs_int_min = 0;
	extargs_int_max = 0;
	extargs_int_set = nullptr;

	extargs_double_default = 0.0;
	extargs_double_min = 0.0;
	extargs_double_max = 0.0;
	extargs_double_set = nullptr;

	extargs_string_default = "";
	extargs_string_set = nullptr;

	extargs_ipaddr_default = 0;

	args_existed = 0;
	extargs_int_value = 0;
	extargs_double_value = 0.0;
	extargs_string_value = "";
	extargs_ipaddr_value = 0;

	memset(pad, 0, sizeof(pad));
}

/***************************************************************************
  函数名称：
  功    能：int型额外参数（范围 min..max）的构造函数
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* arg_name, const enum ST_EXTARGS_TYPE type, const int ext_num, const int def, const int _min, const int _max)
{
	args_name = (arg_name == nullptr) ? "" : arg_name;
	extargs_type = type;
	extargs_num = ext_num;

	extargs_bool_default = false;

	extargs_int_default = def;
	extargs_int_min = _min;
	extargs_int_max = _max;
	extargs_int_set = nullptr;

	extargs_double_default = 0.0;
	extargs_double_min = 0.0;
	extargs_double_max = 0.0;
	extargs_double_set = nullptr;

	extargs_string_default = "";
	extargs_string_set = nullptr;

	extargs_ipaddr_default = 0;

	args_existed = 0;
	extargs_int_value = def;
	extargs_double_value = 0.0;
	extargs_string_value = "";
	extargs_ipaddr_value = 0;

	memset(pad, 0, sizeof(pad));
}

/***************************************************************************
  函数名称：
  功    能：int型额外参数（集合）的构造函数
  输入参数：def_of_set_pos - 缺省值在集合中的下标
  返 回 值：
  说    明：集合以INVALID_INT_VALUE_OF_SET结尾；下标超范围则缺省0
***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* arg_name, const enum ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const int* const set)
{
	args_name = (arg_name == nullptr) ? "" : arg_name;
	extargs_type = type;
	extargs_num = ext_num;

	extargs_bool_default = false;

	extargs_int_min = 0;
	extargs_int_max = 0;
	extargs_int_set = (int*)set;

	int def = 0;
	if (extargs_type != ST_EXTARGS_TYPE::int_with_set_error && def_of_set_pos >= 0 && set != nullptr) {
		int cnt = 0;
		while (set[cnt] != INVALID_INT_VALUE_OF_SET)
			cnt++;
		if (def_of_set_pos < cnt)
			def = set[def_of_set_pos];
	}
	extargs_int_default = def;

	extargs_double_default = 0.0;
	extargs_double_min = 0.0;
	extargs_double_max = 0.0;
	extargs_double_set = nullptr;

	extargs_string_default = "";
	extargs_string_set = nullptr;

	extargs_ipaddr_default = 0;

	args_existed = 0;
	extargs_int_value = def;
	extargs_double_value = 0.0;
	extargs_string_value = "";
	extargs_ipaddr_value = 0;

	memset(pad, 0, sizeof(pad));
}

/***************************************************************************
  函数名称：
  功    能：double型额外参数（范围 min..max）的构造函数
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* arg_name, const enum ST_EXTARGS_TYPE type, const int ext_num, const double def, const double _min, const double _max)
{
	args_name = (arg_name == nullptr) ? "" : arg_name;
	extargs_type = type;
	extargs_num = ext_num;

	extargs_bool_default = false;

	extargs_int_default = 0;
	extargs_int_min = 0;
	extargs_int_max = 0;
	extargs_int_set = nullptr;

	extargs_double_default = def;
	extargs_double_min = _min;
	extargs_double_max = _max;
	extargs_double_set = nullptr;

	extargs_string_default = "";
	extargs_string_set = nullptr;

	extargs_ipaddr_default = 0;

	args_existed = 0;
	extargs_int_value = 0;
	extargs_double_value = def;
	extargs_string_value = "";
	extargs_ipaddr_value = 0;

	memset(pad, 0, sizeof(pad));
}

/***************************************************************************
  函数名称：
  功    能：double型额外参数（集合）的构造函数
  输入参数：def_of_set_pos - 缺省值在集合中的下标
  返 回 值：
  说    明：集合以INVALID_DOUBLE_VALUE_OF_SET结尾；下标超范围则缺省0
***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* arg_name, const enum ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const double* const set)
{
	args_name = (arg_name == nullptr) ? "" : arg_name;
	extargs_type = type;
	extargs_num = ext_num;

	extargs_bool_default = false;

	extargs_int_default = 0;
	extargs_int_min = 0;
	extargs_int_max = 0;
	extargs_int_set = nullptr;

	extargs_double_min = 0.0;
	extargs_double_max = 0.0;
	extargs_double_set = (double*)set;

	double def = 0.0;
	if (extargs_type != ST_EXTARGS_TYPE::double_with_set_error && def_of_set_pos >= 0 && set != nullptr) {
		int cnt = 0;
		while (set[cnt] != INVALID_DOUBLE_VALUE_OF_SET)
			cnt++;
		if (def_of_set_pos < cnt)
			def = set[def_of_set_pos];
	}
	extargs_double_default = def;

	extargs_string_default = "";
	extargs_string_set = nullptr;

	extargs_ipaddr_default = 0;

	args_existed = 0;
	extargs_int_value = 0;
	extargs_double_value = def;
	extargs_string_value = "";
	extargs_ipaddr_value = 0;

	memset(pad, 0, sizeof(pad));
}

/***************************************************************************
  函数名称：
  功    能：string型额外参数的构造函数
  输入参数：
  返 回 值：
  说    明：ipaddr类型也使用本构造函数（def为点分十进制字符串，如"192.168.80.230"）
***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* arg_name, const enum ST_EXTARGS_TYPE type, const int ext_num, const string def)
{
	args_name = (arg_name == nullptr) ? "" : arg_name;
	extargs_type = type;
	extargs_num = ext_num;

	extargs_bool_default = false;

	extargs_int_default = 0;
	extargs_int_min = 0;
	extargs_int_max = 0;
	extargs_int_set = nullptr;

	extargs_double_default = 0.0;
	extargs_double_min = 0.0;
	extargs_double_max = 0.0;
	extargs_double_set = nullptr;

	extargs_string_default = def;
	extargs_string_set = nullptr;

	extargs_ipaddr_default = 0;
	/* ipaddr类型的缺省值：把点分十进制字符串转为u_int32，失败则保持0（即0.0.0.0） */
	if (extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default || extargs_type == ST_EXTARGS_TYPE::ipaddr_with_error)
		aat_str_to_ipaddr(def, extargs_ipaddr_default);

	args_existed = 0;
	extargs_int_value = 0;
	extargs_double_value = 0.0;
	extargs_string_value = def;
	extargs_ipaddr_value = extargs_ipaddr_default;

	memset(pad, 0, sizeof(pad));
}

/***************************************************************************
  函数名称：
  功    能：string型额外参数（集合）的构造函数
  输入参数：def_of_set_pos - 缺省值在集合中的下标
  返 回 值：
  说    明：集合以""结尾；下标超范围则缺省""
***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* arg_name, const enum ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const string* const set)
{
	args_name = (arg_name == nullptr) ? "" : arg_name;
	extargs_type = type;
	extargs_num = ext_num;

	extargs_bool_default = false;

	extargs_int_default = 0;
	extargs_int_min = 0;
	extargs_int_max = 0;
	extargs_int_set = nullptr;

	extargs_double_default = 0.0;
	extargs_double_min = 0.0;
	extargs_double_max = 0.0;
	extargs_double_set = nullptr;

	extargs_string_set = (string*)set;

	string def = "";
	if (extargs_type != ST_EXTARGS_TYPE::str_with_set_error && def_of_set_pos >= 0 && set != nullptr) {
		int cnt = 0;
		while (set[cnt] != "")
			cnt++;
		if (def_of_set_pos < cnt)
			def = set[def_of_set_pos];
	}
	extargs_string_default = def;

	extargs_ipaddr_default = 0;

	args_existed = 0;
	extargs_int_value = 0;
	extargs_double_value = 0.0;
	extargs_string_value = def;
	extargs_ipaddr_value = 0;

	memset(pad, 0, sizeof(pad));
}

/***************************************************************************
  函数名称：
  功    能：析构函数
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
args_analyse_tools::~args_analyse_tools()
{
}

/* ================================ 外取参数 ================================ */

/***************************************************************************
  函数名称：
  功    能：返回参数名称（如"--help"）
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const string args_analyse_tools::get_name() const
{
	return args_name;
}

/***************************************************************************
  函数名称：
  功    能：判断某参数是否在命令行中出现过
  输入参数：
  返 回 值：1 - 出现过 / 0 - 未出现
  说    明：
***************************************************************************/
const int args_analyse_tools::existed() const
{
	return args_existed;
}

/***************************************************************************
  函数名称：
  功    能：返回int型额外参数的值
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const int args_analyse_tools::get_int() const
{
	return extargs_int_value;
}

/***************************************************************************
  函数名称：
  功    能：返回double型额外参数的值
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const double args_analyse_tools::get_double() const
{
	return extargs_double_value;
}

/***************************************************************************
  函数名称：
  功    能：返回string型额外参数的值
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const string args_analyse_tools::get_string() const
{
	return extargs_string_value;
}

/***************************************************************************
  函数名称：
  功    能：返回IP地址型额外参数的值（u_int32，如0x7f000001）
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const u_int args_analyse_tools::get_ipaddr() const
{
	return extargs_ipaddr_value;
}

/***************************************************************************
  函数名称：
  功    能：返回IP地址型额外参数的值（点分十进制字符串，如"127.0.0.1"）
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const string args_analyse_tools::get_str_ipaddr() const
{
	return aat_ipaddr_to_str(extargs_ipaddr_value);
}

/* ================================ 内部辅助 ================================ */

/***************************************************************************
  函数名称：
  功    能：返回类型名称字符串（表格打印用）
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const char* args_analyse_tools::get_extargs_type_str() const
{
	switch (extargs_type) {
	case ST_EXTARGS_TYPE::null:                 return "Null";
	case ST_EXTARGS_TYPE::boolean:              return "Bool";
	case ST_EXTARGS_TYPE::int_with_default:     return "IntWithDefault";
	case ST_EXTARGS_TYPE::int_with_error:       return "IntWithError";
	case ST_EXTARGS_TYPE::int_with_set_default: return "IntSETWithDefault";
	case ST_EXTARGS_TYPE::int_with_set_error:   return "IntSETWithError";
	case ST_EXTARGS_TYPE::double_with_default:     return "DoubleWithDefault";
	case ST_EXTARGS_TYPE::double_with_error:       return "DoubleWithError";
	case ST_EXTARGS_TYPE::double_with_set_default: return "DoubleSETWithDefault";
	case ST_EXTARGS_TYPE::double_with_set_error:   return "DoubleSETWithError";
	case ST_EXTARGS_TYPE::str:                  return "String";
	case ST_EXTARGS_TYPE::str_with_set_default: return "StringSETWithDefault";
	case ST_EXTARGS_TYPE::str_with_set_error:   return "StringSETWithError";
	case ST_EXTARGS_TYPE::ipaddr_with_default:  return "IpAddrWithDefault";
	case ST_EXTARGS_TYPE::ipaddr_with_error:    return "IpAddrWithError";
	case ST_EXTARGS_TYPE::tmax:                 return "TMax";
	}
	return "Unknown";
}

/***************************************************************************
  函数名称：
  功    能：返回类型的基础名称字符串（错误提示用，小写）
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const char* args_analyse_tools::get_extargs_base_type_str() const
{
	switch (extargs_type) {
	case ST_EXTARGS_TYPE::boolean:
		return "bool";
	case ST_EXTARGS_TYPE::int_with_default:
	case ST_EXTARGS_TYPE::int_with_error:
	case ST_EXTARGS_TYPE::int_with_set_default:
	case ST_EXTARGS_TYPE::int_with_set_error:
		return "int";
	case ST_EXTARGS_TYPE::double_with_default:
	case ST_EXTARGS_TYPE::double_with_error:
	case ST_EXTARGS_TYPE::double_with_set_default:
	case ST_EXTARGS_TYPE::double_with_set_error:
		return "double";
	case ST_EXTARGS_TYPE::str:
	case ST_EXTARGS_TYPE::str_with_set_default:
	case ST_EXTARGS_TYPE::str_with_set_error:
		return "string";
	case ST_EXTARGS_TYPE::ipaddr_with_default:
	case ST_EXTARGS_TYPE::ipaddr_with_error:
		return "ip";
	default:
		break;
	}
	return "unknown";
}

/***************************************************************************
  函数名称：
  功    能：返回本参数的缺省值字符串（用于打印）
  输入参数：
  返 回 值：
  说    明：string空则返回空串（是否用/代替由调用者决定）
***************************************************************************/
const string args_analyse_tools::get_parameter() const
{
	ostringstream out;

	switch (extargs_type) {
	case ST_EXTARGS_TYPE::boolean:
		out << (extargs_bool_default ? "true" : "false");
		break;
	case ST_EXTARGS_TYPE::int_with_default:
	case ST_EXTARGS_TYPE::int_with_error:
	case ST_EXTARGS_TYPE::int_with_set_default:
	case ST_EXTARGS_TYPE::int_with_set_error:
		out << extargs_int_default;
		break;
	case ST_EXTARGS_TYPE::double_with_default:
	case ST_EXTARGS_TYPE::double_with_error:
	case ST_EXTARGS_TYPE::double_with_set_default:
	case ST_EXTARGS_TYPE::double_with_set_error:
		out << extargs_double_default;
		break;
	case ST_EXTARGS_TYPE::str:
	case ST_EXTARGS_TYPE::str_with_set_default:
	case ST_EXTARGS_TYPE::str_with_set_error:
		out << extargs_string_default;
		break;
	case ST_EXTARGS_TYPE::ipaddr_with_default:
	case ST_EXTARGS_TYPE::ipaddr_with_error:
		if (extargs_ipaddr_default != 0)
			out << aat_ipaddr_to_str(extargs_ipaddr_default);
		break;
	default:
		break;
	}

	return out.str();
}

/***************************************************************************
  函数名称：
  功    能：返回本参数当前值字符串（用于打印）
  输入参数：
  返 回 值：
  说    明：未出现过返回/，空串也返回/
***************************************************************************/
const string args_analyse_tools::get_value() const
{
	if (!args_existed)
		return "/";

	ostringstream out;

	switch (extargs_type) {
	case ST_EXTARGS_TYPE::boolean:
		out << "true";
		break;
	case ST_EXTARGS_TYPE::int_with_default:
	case ST_EXTARGS_TYPE::int_with_error:
	case ST_EXTARGS_TYPE::int_with_set_default:
	case ST_EXTARGS_TYPE::int_with_set_error:
		out << extargs_int_value;
		break;
	case ST_EXTARGS_TYPE::double_with_default:
	case ST_EXTARGS_TYPE::double_with_error:
	case ST_EXTARGS_TYPE::double_with_set_default:
	case ST_EXTARGS_TYPE::double_with_set_error:
		out << extargs_double_value;
		break;
	case ST_EXTARGS_TYPE::str:
	case ST_EXTARGS_TYPE::str_with_set_default:
	case ST_EXTARGS_TYPE::str_with_set_error:
		if (!extargs_string_value.empty())
			out << extargs_string_value;
		else
			out << "/";
		break;
	case ST_EXTARGS_TYPE::ipaddr_with_default:
	case ST_EXTARGS_TYPE::ipaddr_with_error:
		out << aat_ipaddr_to_str(extargs_ipaddr_value);
		break;
	default:
		out << "/";
		break;
	}

	return out.str();
}

/***************************************************************************
  函数名称：
  功    能：返回本参数的范围/集合字符串（用于打印）
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
const string args_analyse_tools::get_range() const
{
	ostringstream out;

	switch (extargs_type) {
	case ST_EXTARGS_TYPE::int_with_default:
	case ST_EXTARGS_TYPE::int_with_error:
		out << extargs_int_min << ".." << extargs_int_max;
		break;
	case ST_EXTARGS_TYPE::int_with_set_default:
	case ST_EXTARGS_TYPE::int_with_set_error:
		if (extargs_int_set != nullptr) {
			for (int i = 0; extargs_int_set[i] != INVALID_INT_VALUE_OF_SET; i++) {
				if (i > 0)
					out << "/";
				out << extargs_int_set[i];
			}
		}
		break;
	case ST_EXTARGS_TYPE::double_with_default:
	case ST_EXTARGS_TYPE::double_with_error:
		out << extargs_double_min << ".." << extargs_double_max;
		break;
	case ST_EXTARGS_TYPE::double_with_set_default:
	case ST_EXTARGS_TYPE::double_with_set_error:
		if (extargs_double_set != nullptr) {
			for (int i = 0; extargs_double_set[i] != INVALID_DOUBLE_VALUE_OF_SET; i++) {
				if (i > 0)
					out << "/";
				out << extargs_double_set[i];
			}
		}
		break;
	case ST_EXTARGS_TYPE::str_with_set_default:
	case ST_EXTARGS_TYPE::str_with_set_error:
		if (extargs_string_set != nullptr) {
			for (int i = 0; extargs_string_set[i] != ""; i++) {
				if (i > 0)
					out << "/";
				out << extargs_string_set[i];
			}
		}
		break;
	default:
		out << "/";
		break;
	}

	return out.str();
}

/***************************************************************************
  函数名称：
  功    能：解析本参数的附加参数值，写入对应value
  输入参数：ext - 附加参数原始字符串
  返 回 值：0 - 成功；-1 - 失败（错误信息已打印）
  说    明：
***************************************************************************/
int args_analyse_tools::parse_extargs(const char* const ext)
{
	string val = (ext == nullptr) ? "" : ext;

	switch (extargs_type) {
	case ST_EXTARGS_TYPE::int_with_default:
	case ST_EXTARGS_TYPE::int_with_error:
	case ST_EXTARGS_TYPE::int_with_set_default:
	case ST_EXTARGS_TYPE::int_with_set_error:
	{
		int v;
		bool ok = aat_str_to_int(val, v);
		bool in_range = ok;

		if (ok) {
			if (extargs_type == ST_EXTARGS_TYPE::int_with_default || extargs_type == ST_EXTARGS_TYPE::int_with_error) {
				in_range = (v >= extargs_int_min && v <= extargs_int_max);
			}
			else {
				in_range = false;
				if (extargs_int_set != nullptr) {
					for (int i = 0; extargs_int_set[i] != INVALID_INT_VALUE_OF_SET; i++) {
						if (v == extargs_int_set[i]) {
							in_range = true;
							break;
						}
					}
				}
			}
		}

		if (!in_range) {
			if (extargs_type == ST_EXTARGS_TYPE::int_with_default || extargs_type == ST_EXTARGS_TYPE::int_with_set_default) {
				extargs_int_value = extargs_int_default;
				return 0;
			}
			/* error类型：打印错误 */
			cout << "参数[" << args_name << "]的附加参数值(" << val << ")非法. (类型:" << get_extargs_base_type_str();
			if (extargs_type == ST_EXTARGS_TYPE::int_with_error)
				cout << ", 取值范围[" << extargs_int_min << ".." << extargs_int_max << "]";
			else if (extargs_type == ST_EXTARGS_TYPE::int_with_set_error && extargs_int_set != nullptr)
				cout << ", 可取值[" << get_range() << "]";
			cout << ")" << endl << endl;
			return -1;
		}

		extargs_int_value = v;
		return 0;
	}
	case ST_EXTARGS_TYPE::double_with_default:
	case ST_EXTARGS_TYPE::double_with_error:
	case ST_EXTARGS_TYPE::double_with_set_default:
	case ST_EXTARGS_TYPE::double_with_set_error:
	{
		double v;
		bool ok = aat_str_to_double(val, v);
		bool in_range = ok;

		if (ok) {
			if (extargs_type == ST_EXTARGS_TYPE::double_with_default || extargs_type == ST_EXTARGS_TYPE::double_with_error) {
				in_range = (v >= extargs_double_min && v <= extargs_double_max);
			}
			else {
				in_range = false;
				if (extargs_double_set != nullptr) {
					for (int i = 0; extargs_double_set[i] != INVALID_DOUBLE_VALUE_OF_SET; i++) {
						if (v >= extargs_double_set[i] - DOUBLE_DELTA && v <= extargs_double_set[i] + DOUBLE_DELTA) {
							in_range = true;
							break;
						}
					}
				}
			}
		}

		if (!in_range) {
			if (extargs_type == ST_EXTARGS_TYPE::double_with_default || extargs_type == ST_EXTARGS_TYPE::double_with_set_default) {
				extargs_double_value = extargs_double_default;
				return 0;
			}
			cout << "参数[" << args_name << "]的附加参数值(" << val << ")非法. (类型:" << get_extargs_base_type_str();
			if (extargs_type == ST_EXTARGS_TYPE::double_with_error)
				cout << ", 取值范围[" << extargs_double_min << ".." << extargs_double_max << "]";
			else if (extargs_type == ST_EXTARGS_TYPE::double_with_set_error && extargs_double_set != nullptr)
				cout << ", 可取值[" << get_range() << "]";
			cout << ")" << endl << endl;
			return -1;
		}

		extargs_double_value = v;
		return 0;
	}
	case ST_EXTARGS_TYPE::str:
		extargs_string_value = val;
		return 0;
	case ST_EXTARGS_TYPE::str_with_set_default:
	case ST_EXTARGS_TYPE::str_with_set_error:
	{
		bool in_set = false;
		if (extargs_string_set != nullptr) {
			for (int i = 0; extargs_string_set[i] != ""; i++) {
				if (val == extargs_string_set[i]) {
					in_set = true;
					break;
				}
			}
		}

		if (!in_set) {
			if (extargs_type == ST_EXTARGS_TYPE::str_with_set_default) {
				extargs_string_value = extargs_string_default;
				return 0;
			}
			cout << "参数[" << args_name << "]的附加参数值(" << val << ")非法. (类型:" << get_extargs_base_type_str();
			if (extargs_string_set != nullptr)
				cout << ", 可取值[" << get_range() << "]";
			cout << ")" << endl << endl;
			return -1;
		}

		extargs_string_value = val;
		return 0;
	}
	case ST_EXTARGS_TYPE::ipaddr_with_default:
	case ST_EXTARGS_TYPE::ipaddr_with_error:
	{
		u_int v;
		bool ok = aat_str_to_ipaddr(val, v);

		if (!ok) {
			if (extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default) {
				extargs_ipaddr_value = extargs_ipaddr_default;
				return 0;
			}
			cout << "参数[" << args_name << "]的附加参数值(" << val << ")非法. (类型:" << get_extargs_base_type_str() << ")" << endl << endl;
			return -1;
		}

		extargs_ipaddr_value = v;
		return 0;
	}
	default:
		break;
	}

	return 0;
}

/* ================================ 友元函数 ================================ */

/***************************************************************************
  函数名称：
  功    能：对命令行参数进行分析
  输入参数：argc/argv - main的argc/argv
		   args       - 参数表（以默认构造的args_analyse_tools()为结束标记）
		   follow_up_args - 是否需要固定参数，1-需要 / 0-不需要
  返 回 值：>=0 - 分析成功，返回固定参数的起始下标（无固定参数时返回argc）
		   -1  - 分析失败（错误信息已打印）
  说    明：
***************************************************************************/
int args_analyse_process(const int argc, const char* const *const argv, args_analyse_tools* const args, const int follow_up_args)
{
	/* 统计参数表项数 */
	int arg_count = 0;
	while (args[arg_count].extargs_type != ST_EXTARGS_TYPE::null)
		arg_count++;

	int i = 1;
	while (i < argc) {
		const char* const cur = argv[i];

		/* 不是--开头的：属于固定参数，必须位于所有选项参数之后 */
		if (cur == nullptr || cur[0] != '-' || cur[1] != '-') {
			if (follow_up_args > 0)
				return i;
			cout << "参数[" << (cur == nullptr ? "" : cur) << "]格式非法(不是--开头的有效内容)." << endl << endl;
			return -1;
		}

		/* 在参数表中查找 */
		int found = -1;
		for (int k = 0; k < arg_count; k++) {
			if (args[k].args_name == cur) {
				found = k;
				break;
			}
		}

		if (found < 0) {
			cout << "参数[" << cur << "]非法." << endl << endl;
			return -1;
		}

		/* 重复出现 */
		if (args[found].args_existed != 0) {
			cout << "参数[" << cur << "]重复." << endl << endl;
			return -1;
		}

		args[found].args_existed = 1;

		/* 处理附加参数 */
		int consumed = 0;
		if (args[found].extargs_num > 0) {
			if (i + 1 >= argc) {
				string def = args[found].get_parameter();
				cout << "参数[" << cur << "]的附加参数不足. (类型:" << args[found].get_extargs_base_type_str();
				if (!def.empty())
					cout << " 缺省:" << def;
				cout << ")" << endl << endl;
				return -1;
			}

			if (args[found].parse_extargs(argv[i + 1]) < 0)
				return -1;
			consumed = args[found].extargs_num;
		}

		i += 1 + consumed;
	}

	return argc;
}

/***************************************************************************
  函数名称：
  功    能：打印参数分析结果表
  输入参数：args - 参数表（以默认构造的args_analyse_tools()为结束标记）
  返 回 值：0
  说    明：
***************************************************************************/
int args_analyse_print(const args_analyse_tools* const args)
{
	/* 统计参数表项数 */
	int arg_count = 0;
	while (args[arg_count].extargs_type != ST_EXTARGS_TYPE::null)
		arg_count++;

	/* 计算各列宽度 */
	size_t wname = 4;		//"name"
	size_t wtype = 4;		//"type"
	size_t wdef = 7;		//"default"
	size_t wexist = 6;		//"exists"
	size_t wval = 5;		//"value"
	size_t wrange = 8;		//"range/set"

	for (int i = 0; i < arg_count; i++) {
		if (args[i].args_name.size() > wname)
			wname = args[i].args_name.size();

		string type_str = args[i].get_extargs_type_str();
		if (type_str.size() > wtype)
			wtype = type_str.size();

		string def = args[i].get_parameter();
		if (def.empty())
			def = "/";
		if (def.size() > wdef)
			wdef = def.size();

		if (args[i].args_existed != 0) {
			string val = args[i].get_value();
			if (val.size() > wval)
				wval = val.size();
		}

		string range_str = args[i].get_range();
		if (range_str.size() > wrange)
			wrange = range_str.size();
	}

	/* 行总宽 = 前导空格 + 各列（内容宽+1） */
	size_t total = 1 + (wname + 1) + (wtype + 1) + (wdef + 1) + (wexist + 1) + (wval + 1) + wrange;
	string line(total + 1, '=');

	cout << "args_list:" << endl;
	cout << line << endl;
	cout << " " << left << setw(wname + 1) << "name"
		 << left << setw(wtype + 1) << "type"
		 << left << setw(wdef + 1) << "default"
		 << left << setw(wexist + 1) << "exists"
		 << left << setw(wval + 1) << "value"
		 << "range/set" << endl;
	cout << line << endl;

	for (int i = 0; i < arg_count; i++) {
		string def = args[i].get_parameter();
		if (def.empty())
			def = "/";

		cout << " " << left << setw(wname + 1) << args[i].args_name
			 << left << setw(wtype + 1) << args[i].get_extargs_type_str()
			 << left << setw(wdef + 1) << def
			 << left << setw(wexist + 1) << args[i].args_existed
			 << left << setw(wval + 1) << args[i].get_value()
			 << args[i].get_range() << endl;
	}

	cout << line << endl;
	cout << endl;

	return 0;
}
