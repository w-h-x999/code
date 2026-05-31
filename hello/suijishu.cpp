#include <iostream>
using namespace std;
#include <ctime>
int main()
{
    srand((unsigned int)time(NULL));
    int a = rand() % 100 + 1;
    int i = 0;
    while (1)
    {
        cin >> i;
        if (i > a)
            cout << "猜大了" << endl;
        else if (i < a)
            cout << "猜小了" << endl;
        else
        {
            cout << "猜对了" << endl;
            break;
        }
    }
    return 0;
}