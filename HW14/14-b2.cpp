#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <time.h>
using namespace std;

#ifdef _WIN32
#define SUITS "cdhs"
#else
#define SUITS "CDHS"
#endif

int print(const char *prompt, const bool landlord, const unsigned long long player)
{
    int k, card;

    cout << prompt;
    for (k = 0; k < 52; k++)
    {
        card = (k % 4) * 13;
        if (k / 4 <= 10)
            card += k / 4 + 2;
        else if (k / 4 == 12)
            card += 1;
        if (player & (1ULL << card))
        {
            cout << SUITS[card / 13];
            if (card % 13 == 0)
                cout << 'A';
            else if (card % 13 == 1)
                cout << '2';
            else if (card % 13 == 9)
                cout << 'T';
            else if (card % 13 == 10)
                cout << 'J';
            else if (card % 13 == 11)
                cout << 'Q';
            else if (card % 13 == 12)
                cout << 'K';
            else
                cout << card % 13 + 1;
            cout << ' ';
        }
    }
    if (player & (1ULL << 52))
        cout << "RJ ";
    if (player & (1ULL << 53))
        cout << "BJ ";
    if (landlord)
        cout << "(地主)";
    cout << endl;

    return 0;
}

int deal(unsigned long long *player)
{
    int i, j, card, landlord;

    srand((unsigned)time(NULL));
    for (i = 0; i < 17; i++)
    {
        for (j = 0; j < 3; j++)
        {
            do
            {
                card = rand() % 54;
            } while ((player[0] | player[1] | player[2]) & (1ULL << card));
            player[j] |= 1ULL << card;
        }
        cout << "第" << i + 1 << "轮结束：" << endl;
        print("甲的牌：", false, player[0]);
        print("乙的牌：", false, player[1]);
        print("丙的牌：", false, player[2]);
    }

    cout << endl;
    cout << "请选择一个地主[0-2]：";
    cin >> landlord;
    while (landlord < 0 || landlord > 2)
    {
        cout << "输入错误，请重新选择[0-2]：";
        cin >> landlord;
    }
    cout << endl;

    for (card = 0; card < 54; card++)
    {
        if (!((player[0] | player[1] | player[2]) & (1ULL << card)))
            player[landlord] |= 1ULL << card;
    }

    return landlord;
}

int main()
{
    unsigned long long player[3] = { 0 };
    int landlord;

    cout << "按回车键开始发牌";
    while (getchar() != '\n')
        ;

    landlord = deal(player);
    print("甲的牌：", (landlord == 0), player[0]);
    print("乙的牌：", (landlord == 1), player[1]);
    print("丙的牌：", (landlord == 2), player[2]);

    return 0;
}