#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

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

static void show_save(const struct game_save *s)
{
    printf("          玩家昵称：%s\n", s->name);
    printf("            生命值：%u\n", s->hp);
    printf("            力量值：%u\n", s->strength);
    printf("            体质值：%u\n", s->physique);
    printf("            灵巧值：%u\n", s->dexterity);
    printf("            金钱值：%u\n", s->money);
    printf("            名声值：%u\n", s->fame);
    printf("            魅力值：%u\n", s->charm);
    printf("游戏累计时间(us)值：%llu\n", s->playtime);
    printf("        移动速度值：%u\n", s->move_speed);
    printf("        攻击速度值：%u\n", s->attack_speed);
    printf("        攻击范围值：%u\n", s->attack_range);
    printf("          攻击力值：%u\n", s->attack);
    printf("          防御力值：%u\n", s->defense);
    printf("          敏捷度值：%u\n", s->agility);
    printf("            智力值：%u\n", s->intelligence);
    printf("            经验值：%u\n", s->exp);
    printf("            等级值：%u\n", s->level);
    printf("            魔法值：%u\n", s->mana);
    printf("        消耗魔法值：%u\n", s->mana_cost);
    printf("      魔法伤害力值：%u\n", s->magic_damage);
    printf("          命中率值：%u\n", s->hit_rate);
    printf("      魔法防御力值：%u\n", s->magic_defense);
    printf("          暴击率值：%u\n", s->crit_rate);
    printf("            耐力值：%u\n", s->stamina);
}

static int in_range(unsigned long long v, unsigned long long lo, unsigned long long hi)
{
    return v >= lo && v <= hi;
}

int read_save(void)
{
    FILE *fp;
    struct game_save s;

    fp = fopen("game.dat", "rb");
    if (fp == NULL) {
        printf("文件打开失败\n");
        return -1;
    }

    fread(&s, 1, sizeof(struct game_save), fp);
    fclose(fp);

    show_save(&s);
    return 0;
}

int modify_save(void)
{
    FILE *fp;
    struct game_save s;
    int choice;
    int saved = 0;

    fp = fopen("game.dat", "rb+");
    if (fp == NULL) {
        printf("文件打开失败\n");
        return -1;
    }

    fread(&s, 1, sizeof(struct game_save), fp);

    while (1) {
        unsigned long long v;
        printf("===== 存档修改菜单 =====\n");
        printf("1.玩家昵称  2.生命值  3.力量值  4.体质值  5.灵巧值\n");
        printf("6.金钱值  7.名声值  8.魅力值  9.累计时间  10.移动速度\n");
        printf("11.攻击速度  12.攻击范围  13.攻击力  14.防御力  15.敏捷度\n");
        printf("16.智力  17.经验  18.等级  19.魔法值  20.消耗魔法值\n");
        printf("21.魔法伤害力  22.命中率  23.魔法防御力  24.暴击率  25.耐力\n");
        printf("0.放弃退出    99.存盘退出\n");

        if (scanf("%d", &choice) != 1)
            break;

        if (choice == 0)
            break;
        if (choice == 99) {
            saved = 1;
            break;
        }

        switch (choice) {
        case 1: {
            char name[16];
            scanf("%15s", name);
            strncpy(s.name, name, 15);
            s.name[15] = '\0';
            break;
        }
        case 2:  scanf("%llu", &v); if (in_range(v, 0, 10000)) s.hp = (unsigned short)v; else printf("超出范围，修改无效\n"); break;
        case 3:  scanf("%llu", &v); if (in_range(v, 0, 10000)) s.strength = (unsigned short)v; else printf("超出范围，修改无效\n"); break;
        case 4:  scanf("%llu", &v); if (in_range(v, 0, 8192)) s.physique = (unsigned short)v; else printf("超出范围，修改无效\n"); break;
        case 5:  scanf("%llu", &v); if (in_range(v, 0, 1024)) s.dexterity = (unsigned short)v; else printf("超出范围，修改无效\n"); break;
        case 6:  scanf("%llu", &v); if (in_range(v, 0, 100000000U)) s.money = (unsigned int)v; else printf("超出范围，修改无效\n"); break;
        case 7:  scanf("%llu", &v); if (in_range(v, 0, 1000000U)) s.fame = (unsigned int)v; else printf("超出范围，修改无效\n"); break;
        case 8:  scanf("%llu", &v); if (in_range(v, 0, 1000000U)) s.charm = (unsigned int)v; else printf("超出范围，修改无效\n"); break;
        case 9:  scanf("%llu", &v); if (in_range(v, 0, 10000000000000000ULL)) s.playtime = v; else printf("超出范围，修改无效\n"); break;
        case 10: scanf("%llu", &v); if (in_range(v, 0, 100)) s.move_speed = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 11: scanf("%llu", &v); if (in_range(v, 0, 100)) s.attack_speed = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 12: scanf("%llu", &v); if (in_range(v, 0, 100)) s.attack_range = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 13: scanf("%llu", &v); if (in_range(v, 0, 2000)) s.attack = (unsigned short)v; else printf("超出范围，修改无效\n"); break;
        case 14: scanf("%llu", &v); if (in_range(v, 0, 2000)) s.defense = (unsigned short)v; else printf("超出范围，修改无效\n"); break;
        case 15: scanf("%llu", &v); if (in_range(v, 0, 100)) s.agility = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 16: scanf("%llu", &v); if (in_range(v, 0, 100)) s.intelligence = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 17: scanf("%llu", &v); if (in_range(v, 0, 100)) s.exp = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 18: scanf("%llu", &v); if (in_range(v, 0, 100)) s.level = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 19: scanf("%llu", &v); if (in_range(v, 0, 10000)) s.mana = (unsigned short)v; else printf("超出范围，修改无效\n"); break;
        case 20: scanf("%llu", &v); if (in_range(v, 0, 100)) s.mana_cost = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 21: scanf("%llu", &v); if (in_range(v, 0, 100)) s.magic_damage = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 22: scanf("%llu", &v); if (in_range(v, 0, 100)) s.hit_rate = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 23: scanf("%llu", &v); if (in_range(v, 0, 100)) s.magic_defense = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 24: scanf("%llu", &v); if (in_range(v, 0, 100)) s.crit_rate = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        case 25: scanf("%llu", &v); if (in_range(v, 0, 100)) s.stamina = (unsigned char)v; else printf("超出范围，修改无效\n"); break;
        default: break;
        }

        show_save(&s);
    }

    if (saved) {
        fseek(fp, 0, SEEK_SET);
        fwrite(&s, 1, sizeof(struct game_save), fp);
    }
    fclose(fp);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < 2)
        return 0;

    if (strcmp(argv[1], "--read") == 0)
        return read_save();
    else if (strcmp(argv[1], "--modify") == 0)
        return modify_save();

    return 0;
}
