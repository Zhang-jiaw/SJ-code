#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

#if defined(_WIN32)
#include <conio.h>
#define READ_KEY() _getch()
#else
#include <cstdio>
#define READ_KEY() getchar()
#endif

#pragma pack(push, 1)
struct game_save {
    char             name[16];
    unsigned short   hp;
    unsigned short   strength;
    unsigned short   physique;
    unsigned short   dexterity;
    unsigned int     money;
    unsigned int     fame;
    unsigned int     charm;
    unsigned long long playtime;
    unsigned char    move_speed;
    unsigned char    attack_speed;
    unsigned char    attack_range;
    unsigned char    reserved;
    unsigned short   attack;
    unsigned short   defense;
    unsigned char    agility;
    unsigned char    intelligence;
    unsigned char    exp;
    unsigned char    level;
    unsigned short   mana;
    unsigned char    mana_cost;
    unsigned char    magic_damage;
    unsigned char    hit_rate;
    unsigned char    magic_defense;
    unsigned char    crit_rate;
    unsigned char    stamina;
};
#pragma pack(pop)

static void show_save(const game_save &s)
{
    cout << "          玩家昵称：" << s.name << endl;
    cout << "            生命值：" << s.hp << endl;
    cout << "            力量值：" << s.strength << endl;
    cout << "            体质值：" << s.physique << endl;
    cout << "            灵巧值：" << s.dexterity << endl;
    cout << "            金钱值：" << s.money << endl;
    cout << "            名声值：" << s.fame << endl;
    cout << "            魅力值：" << s.charm << endl;
    cout << "游戏累计时间(us)值：" << s.playtime << endl;
    cout << "        移动速度值：" << (int)s.move_speed << endl;
    cout << "        攻击速度值：" << (int)s.attack_speed << endl;
    cout << "        攻击范围值：" << (int)s.attack_range << endl;
    cout << "          攻击力值：" << s.attack << endl;
    cout << "          防御力值：" << s.defense << endl;
    cout << "          敏捷度值：" << (int)s.agility << endl;
    cout << "            智力值：" << (int)s.intelligence << endl;
    cout << "            经验值：" << (int)s.exp << endl;
    cout << "            等级值：" << (int)s.level << endl;
    cout << "            魔法值：" << s.mana << endl;
    cout << "        消耗魔法值：" << (int)s.mana_cost << endl;
    cout << "      魔法伤害力值：" << (int)s.magic_damage << endl;
    cout << "          命中率值：" << (int)s.hit_rate << endl;
    cout << "      魔法防御力值：" << (int)s.magic_defense << endl;
    cout << "          暴击率值：" << (int)s.crit_rate << endl;
    cout << "            耐力值：" << (int)s.stamina << endl;
}

static bool in_range(unsigned long long v, unsigned long long lo, unsigned long long hi)
{
    return v >= lo && v <= hi;
}

static void print_menu(const game_save &s)
{
    cout << "--------------------------------------" << endl;
    cout << "  游戏存档文件修改工具" << endl;
    cout << "  a.玩家昵称    (" << s.name << ")" << endl;
    cout << "  b.生命        (" << s.hp << ")" << endl;
    cout << "  c.力量        (" << s.strength << ")" << endl;
    cout << "  d.体质        (" << s.physique << ")" << endl;
    cout << "  e.灵巧        (" << s.dexterity << ")" << endl;
    cout << "  f.金钱        (" << s.money << ")" << endl;
    cout << "  g.名声        (" << s.fame << ")" << endl;
    cout << "  h.魅力        (" << s.charm << ")" << endl;
    cout << "  i.游戏累计时间(" << s.playtime << ")" << endl;
    cout << "  j.移动速度    (" << (int)s.move_speed << ")" << endl;
    cout << "  k.攻击速度    (" << (int)s.attack_speed << ")" << endl;
    cout << "  l.攻击范围    (" << (int)s.attack_range << ")" << endl;
    cout << "  m.攻击力      (" << s.attack << ")" << endl;
    cout << "  n.防御力      (" << s.defense << ")" << endl;
    cout << "  o.敏捷度      (" << (int)s.agility << ")" << endl;
    cout << "  p.智力        (" << (int)s.intelligence << ")" << endl;
    cout << "  q.经验        (" << (int)s.exp << ")" << endl;
    cout << "  r.等级        (" << (int)s.level << ")" << endl;
    cout << "  s.魔法值      (" << s.mana << ")" << endl;
    cout << "  t.消耗魔法值  (" << (int)s.mana_cost << ")" << endl;
    cout << "  u.魔法伤害力  (" << (int)s.magic_damage << ")" << endl;
    cout << "  v.魔法命中率  (" << (int)s.hit_rate << ")" << endl;
    cout << "  w.魔法防御力  (" << (int)s.magic_defense << ")" << endl;
    cout << "  x.暴击率      (" << (int)s.crit_rate << ")" << endl;
    cout << "  y.耐力        (" << (int)s.stamina << ")" << endl;
    cout << "  0.放弃修改    1.存盘退出" << endl;
    cout << "请选择[a..y, 0..1] ";
}

int read_save()
{
    ifstream gfile;

    gfile.open("game.dat", ios::binary);
    if (!gfile) {
        cout << "无法打开文件" << endl;
        return -1;
    }

    game_save s;
    gfile.read((char *)&s, sizeof(game_save));
    gfile.close();

    show_save(s);
    return 0;
}

int modify_save()
{
    fstream gfile;

    gfile.open("game.dat", ios::binary | ios::in | ios::out);
    if (!gfile) {
        cout << "无法打开文件" << endl;
        return -1;
    }

    game_save s;
    gfile.read((char *)&s, sizeof(game_save));

    bool saved = false;

    while (true) {
        print_menu(s);

        int ch = READ_KEY();
        cout << endl;

        if (ch == '0')
            break;
        if (ch == '1') {
            saved = true;
            break;
        }

        unsigned long long v;
        switch (ch) {
        case 'a': {
            char name[16];
            cout << "请输入 :";
            cin >> name;
            strncpy(s.name, name, 15);
            s.name[15] = '\0';
            break;
        }
        case 'b':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 10000)) s.hp = (unsigned short)v; else cout << "非法的" << endl; break;
        case 'c':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 10000)) s.strength = (unsigned short)v; else cout << "非法的" << endl; break;
        case 'd':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 8192)) s.physique = (unsigned short)v; else cout << "非法的" << endl; break;
        case 'e':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 1024)) s.dexterity = (unsigned short)v; else cout << "非法的" << endl; break;
        case 'f':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100000000)) s.money = (unsigned int)v; else cout << "非法的" << endl; break;
        case 'g':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 1000000)) s.fame = (unsigned int)v; else cout << "非法的" << endl; break;
        case 'h':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 1000000)) s.charm = (unsigned int)v; else cout << "非法的" << endl; break;
        case 'i':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 10000000000000000ULL)) s.playtime = v; else cout << "非法的" << endl; break;
        case 'j':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.move_speed = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'k':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.attack_speed = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'l':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.attack_range = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'm':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 2000)) s.attack = (unsigned short)v; else cout << "非法的" << endl; break;
        case 'n':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 2000)) s.defense = (unsigned short)v; else cout << "非法的" << endl; break;
        case 'o':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.agility = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'p':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.intelligence = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'q':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.exp = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'r':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.level = (unsigned char)v; else cout << "非法的" << endl; break;
        case 's':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 10000)) s.mana = (unsigned short)v; else cout << "非法的" << endl; break;
        case 't':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.mana_cost = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'u':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.magic_damage = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'v':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.hit_rate = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'w':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.magic_defense = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'x':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.crit_rate = (unsigned char)v; else cout << "非法的" << endl; break;
        case 'y':  cout << "请输入 :"; cin >> v; if (in_range(v, 0, 100)) s.stamina = (unsigned char)v; else cout << "非法的" << endl; break;
        default:   cout << "非法的" << endl; break;
        }

        show_save(s);
    }

    if (saved) {
        gfile.seekp(0, ios::beg);
        gfile.write((char *)&s, sizeof(game_save));
    }
    gfile.close();
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
        return 0;

    if (strcmp(argv[1], "--read") == 0)
        return read_save();
    else if (strcmp(argv[1], "--modify") == 0)
        return modify_save();

    return 0;
}
