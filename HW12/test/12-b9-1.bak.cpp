#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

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

int read_save()
{
    ifstream gfile;

    gfile.open("game.dat", ios::binary);
    if (!gfile) {
        cout << "文件打开失败" << endl;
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
        cout << "文件打开失败" << endl;
        return -1;
    }

    game_save s;
    gfile.read((char *)&s, sizeof(game_save));

    bool saved = false;
    int choice;

    while (true) {
        cout << "===== 存档修改菜单 =====" << endl;
        cout << "1.玩家昵称  2.生命值  3.力量值  4.体质值  5.灵巧值" << endl;
        cout << "6.金钱值  7.名声值  8.魅力值  9.累计时间  10.移动速度" << endl;
        cout << "11.攻击速度  12.攻击范围  13.攻击力  14.防御力  15.敏捷度" << endl;
        cout << "16.智力  17.经验  18.等级  19.魔法值  20.消耗魔法值" << endl;
        cout << "21.魔法伤害力  22.命中率  23.魔法防御力  24.暴击率  25.耐力" << endl;
        cout << "0.放弃退出    99.存盘退出" << endl;

        cin >> choice;

        if (choice == 0) {
            break;
        }
        if (choice == 99) {
            saved = true;
            break;
        }

        unsigned long long v;
        switch (choice) {
        case 1: {
            char name[16];
            cin >> name;
            strncpy(s.name, name, 15);
            s.name[15] = '\0';
            break;
        }
        case 2:  cin >> v; if (in_range(v, 0, 10000)) s.hp = (unsigned short)v; else cout << "超出范围，修改无效" << endl; break;
        case 3:  cin >> v; if (in_range(v, 0, 10000)) s.strength = (unsigned short)v; else cout << "超出范围，修改无效" << endl; break;
        case 4:  cin >> v; if (in_range(v, 0, 8192)) s.physique = (unsigned short)v; else cout << "超出范围，修改无效" << endl; break;
        case 5:  cin >> v; if (in_range(v, 0, 1024)) s.dexterity = (unsigned short)v; else cout << "超出范围，修改无效" << endl; break;
        case 6:  cin >> v; if (in_range(v, 0, 100000000)) s.money = (unsigned int)v; else cout << "超出范围，修改无效" << endl; break;
        case 7:  cin >> v; if (in_range(v, 0, 1000000)) s.fame = (unsigned int)v; else cout << "超出范围，修改无效" << endl; break;
        case 8:  cin >> v; if (in_range(v, 0, 1000000)) s.charm = (unsigned int)v; else cout << "超出范围，修改无效" << endl; break;
        case 9:  cin >> v; if (in_range(v, 0, 10000000000000000ULL)) s.playtime = v; else cout << "超出范围，修改无效" << endl; break;
        case 10: cin >> v; if (in_range(v, 0, 100)) s.move_speed = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 11: cin >> v; if (in_range(v, 0, 100)) s.attack_speed = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 12: cin >> v; if (in_range(v, 0, 100)) s.attack_range = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 13: cin >> v; if (in_range(v, 0, 2000)) s.attack = (unsigned short)v; else cout << "超出范围，修改无效" << endl; break;
        case 14: cin >> v; if (in_range(v, 0, 2000)) s.defense = (unsigned short)v; else cout << "超出范围，修改无效" << endl; break;
        case 15: cin >> v; if (in_range(v, 0, 100)) s.agility = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 16: cin >> v; if (in_range(v, 0, 100)) s.intelligence = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 17: cin >> v; if (in_range(v, 0, 100)) s.exp = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 18: cin >> v; if (in_range(v, 0, 100)) s.level = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 19: cin >> v; if (in_range(v, 0, 10000)) s.mana = (unsigned short)v; else cout << "超出范围，修改无效" << endl; break;
        case 20: cin >> v; if (in_range(v, 0, 100)) s.mana_cost = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 21: cin >> v; if (in_range(v, 0, 100)) s.magic_damage = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 22: cin >> v; if (in_range(v, 0, 100)) s.hit_rate = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 23: cin >> v; if (in_range(v, 0, 100)) s.magic_defense = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 24: cin >> v; if (in_range(v, 0, 100)) s.crit_rate = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        case 25: cin >> v; if (in_range(v, 0, 100)) s.stamina = (unsigned char)v; else cout << "超出范围，修改无效" << endl; break;
        default: break;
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
