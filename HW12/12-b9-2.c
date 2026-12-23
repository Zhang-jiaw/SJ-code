#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#include <conio.h>
#define READ_KEY() _getch()
#else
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
    printf("        移动速度值：%d\n", (int)s->move_speed);
    printf("        攻击速度值：%d\n", (int)s->attack_speed);
    printf("        攻击范围值：%d\n", (int)s->attack_range);
    printf("          攻击力值：%u\n", s->attack);
    printf("          防御力值：%u\n", s->defense);
    printf("          敏捷度值：%d\n", (int)s->agility);
    printf("            智力值：%d\n", (int)s->intelligence);
    printf("            经验值：%d\n", (int)s->exp);
    printf("            等级值：%d\n", (int)s->level);
    printf("            魔法值：%u\n", s->mana);
    printf("        消耗魔法值：%d\n", (int)s->mana_cost);
    printf("      魔法伤害力值：%d\n", (int)s->magic_damage);
    printf("          命中率值：%d\n", (int)s->hit_rate);
    printf("      魔法防御力值：%d\n", (int)s->magic_defense);
    printf("          暴击率值：%d\n", (int)s->crit_rate);
    printf("            耐力值：%d\n", (int)s->stamina);
}

static int in_range(unsigned long long v, unsigned long long lo, unsigned long long hi)
{
    return v >= lo && v <= hi;
}

static void print_menu(const struct game_save *s)
{
    printf("--------------------------------------\n");
    printf("  游戏存档文件修改工具\n");
    printf("  a.玩家昵称    (%s)\n", s->name);
    printf("  b.生命        (%u)\n", s->hp);
    printf("  c.力量        (%u)\n", s->strength);
    printf("  d.体质        (%u)\n", s->physique);
    printf("  e.灵巧        (%u)\n", s->dexterity);
    printf("  f.金钱        (%u)\n", s->money);
    printf("  g.名声        (%u)\n", s->fame);
    printf("  h.魅力        (%u)\n", s->charm);
    printf("  i.游戏累计时间(%llu)\n", s->playtime);
    printf("  j.移动速度    (%d)\n", (int)s->move_speed);
    printf("  k.攻击速度    (%d)\n", (int)s->attack_speed);
    printf("  l.攻击范围    (%d)\n", (int)s->attack_range);
    printf("  m.攻击力      (%u)\n", s->attack);
    printf("  n.防御力      (%u)\n", s->defense);
    printf("  o.敏捷度      (%d)\n", (int)s->agility);
    printf("  p.智力        (%d)\n", (int)s->intelligence);
    printf("  q.经验        (%d)\n", (int)s->exp);
    printf("  r.等级        (%d)\n", (int)s->level);
    printf("  s.魔法值      (%u)\n", s->mana);
    printf("  t.消耗魔法值  (%d)\n", (int)s->mana_cost);
    printf("  u.魔法伤害力  (%d)\n", (int)s->magic_damage);
    printf("  v.魔法命中率  (%d)\n", (int)s->hit_rate);
    printf("  w.魔法防御力  (%d)\n", (int)s->magic_defense);
    printf("  x.暴击率      (%d)\n", (int)s->crit_rate);
    printf("  y.耐力        (%d)\n", (int)s->stamina);
    printf("  0.放弃修改    1.存盘退出\n");
    printf("请选择[a..y, 0..1] ");
}

int read_save(void)
{
    FILE *fp;

    fp = fopen("game.dat", "rb");
    if (!fp) {
        printf("无法打开文件\n");
        return -1;
    }

    struct game_save s;
    fread(&s, 1, sizeof(struct game_save), fp);
    fclose(fp);

    show_save(&s);
    return 0;
}

int modify_save(void)
{
    FILE *fp;

    fp = fopen("game.dat", "rb+");
    if (!fp) {
        printf("无法打开文件\n");
        return -1;
    }

    struct game_save s;
    fread(&s, 1, sizeof(struct game_save), fp);

    int saved = 0;

    while (1) {
        print_menu(&s);

        int ch = READ_KEY();
        printf("\n");

        if (ch == '0')
            break;
        if (ch == '1') {
            saved = 1;
            break;
        }

        unsigned long long v;
        switch (ch) {
        case 'a': {
            char name[16];
            printf("请输入 :");
            scanf("%s", name);
            strncpy(s.name, name, 15);
            s.name[15] = '\0';
            break;
        }
        case 'b':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 10000)) s.hp = (unsigned short)v; else printf("非法的\n"); break;
        case 'c':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 10000)) s.strength = (unsigned short)v; else printf("非法的\n"); break;
        case 'd':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 8192)) s.physique = (unsigned short)v; else printf("非法的\n"); break;
        case 'e':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 1024)) s.dexterity = (unsigned short)v; else printf("非法的\n"); break;
        case 'f':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100000000)) s.money = (unsigned int)v; else printf("非法的\n"); break;
        case 'g':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 1000000)) s.fame = (unsigned int)v; else printf("非法的\n"); break;
        case 'h':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 1000000)) s.charm = (unsigned int)v; else printf("非法的\n"); break;
        case 'i':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 10000000000000000ULL)) s.playtime = v; else printf("非法的\n"); break;
        case 'j':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.move_speed = (unsigned char)v; else printf("非法的\n"); break;
        case 'k':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.attack_speed = (unsigned char)v; else printf("非法的\n"); break;
        case 'l':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.attack_range = (unsigned char)v; else printf("非法的\n"); break;
        case 'm':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 2000)) s.attack = (unsigned short)v; else printf("非法的\n"); break;
        case 'n':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 2000)) s.defense = (unsigned short)v; else printf("非法的\n"); break;
        case 'o':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.agility = (unsigned char)v; else printf("非法的\n"); break;
        case 'p':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.intelligence = (unsigned char)v; else printf("非法的\n"); break;
        case 'q':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.exp = (unsigned char)v; else printf("非法的\n"); break;
        case 'r':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.level = (unsigned char)v; else printf("非法的\n"); break;
        case 's':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 10000)) s.mana = (unsigned short)v; else printf("非法的\n"); break;
        case 't':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.mana_cost = (unsigned char)v; else printf("非法的\n"); break;
        case 'u':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.magic_damage = (unsigned char)v; else printf("非法的\n"); break;
        case 'v':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.hit_rate = (unsigned char)v; else printf("非法的\n"); break;
        case 'w':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.magic_defense = (unsigned char)v; else printf("非法的\n"); break;
        case 'x':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.crit_rate = (unsigned char)v; else printf("非法的\n"); break;
        case 'y':  printf("请输入 :"); scanf("%llu", &v); if (in_range(v, 0, 100)) s.stamina = (unsigned char)v; else printf("非法的\n"); break;
        default:   printf("非法的\n"); break;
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
