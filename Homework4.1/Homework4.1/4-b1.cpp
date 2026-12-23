#include <iostream>
using namespace std;
void daxie(int num, int flag_of_zero)
{
	switch (num) {
	case 0:
		if (flag_of_zero)	
			cout << "Áã";
		break;
	case 1:
		cout << "Ò¼";
		break;
	case 2:
		cout << "·¡";
		break;
	case 3:
		cout << "Èþ";
		break;
	case 4:
		cout << "ËÁ";
		break;
	case 5:
		cout << "Îé";
		break;
	case 6:
		cout << "Â½";
		break;
	case 7:
		cout << "Æâ";
		break;
	case 8:
		cout << "°Æ";
		break;
	case 9:
		cout << "¾Á";
		break;
	default:
		cout << "error";
		break;
	}
}
void print4(int num) {
    int q = num / 1000;
    int b = num / 100 % 10;
    int s = num / 10 % 10;
    int g = num % 10;
    bool zero = false;
    if (q > 0) {
        daxie(q,0);
        cout << "Çª";
    }
    else if (num > 0) zero = true;
    if (b > 0) {
        if (zero) { daxie(0,0); zero = false; }
        daxie(b,0);
        cout << "°Û";
    }
    else if (s > 0 || g > 0) zero = true;
    if (s > 0) {
        if (zero) { daxie(0,0); zero = false; }
        daxie(s,0);
        cout << "Ê°";
    }
    else if (g > 0) zero = true;
    if (g > 0) {
        if (zero) daxie(0,0);
        daxie(g,0);
    }
}
void printYuan(long long yuan) {
    int yi = yuan / 100000000;
    int wan = (yuan / 10000) % 10000;
    int ge = yuan % 10000;
    if (yi > 0) {
        print4(yi);
        cout << "ÒÚ";
    }
    if (wan > 0) {
        if (yi > 0 && wan < 1000) daxie(0,0);
        print4(wan);
        cout << "Íò";
    }
    if (ge > 0) {
        if ((yi > 0 || wan > 0) && ge < 1000) daxie(0,0);
        print4(ge);
    }
    cout << "Ô²";
}
int main() { 
    cout << "ÇëÊäÈëÒ»¸öÊý×Ö[0,100ÒÚ):\n" ;
    double money;
    cin >> money;
    long long total = llround(money * 100);
    long long yuan = total / 100;
    int jiao = (total % 100) / 10;
    int fen = total % 10;
   
    if (total == 0) {
        daxie(0, 0);
        cout << "Ô²Õû" << endl;
        return 0;
    }
    printYuan(yuan);
    if (jiao == 0 && fen == 0) {
        cout << "Õû";
    }
    else {
        if (jiao > 0) {
            daxie(jiao, 0);
            cout << "½Ç";
        }
        if (fen > 0) {
            daxie(fen, 0);
            cout << "·Ö";
        }
    }
    cout << endl;
    return 0;
}