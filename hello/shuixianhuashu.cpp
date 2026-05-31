#include <iostream>
using namespace std;
int main()
{
    int a, b, c, n = 100;
    do
    {
        a = n / 100;
        b = (n / 10) % 10;
        c = n % 10;
        if (a * a * a + b * b * b + c * c * c == n)
        {
            cout << n << "是水仙花数" << endl;
        }
        n++;
    } while (n <= 999);
    return 0;
}