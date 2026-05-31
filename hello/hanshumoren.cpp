#include <iostream>
using namespace std;
int fun1(int a = 10, int b = 20);
int main()
{
    cout << fun1() << endl;
    return 0;
}
int fun1(int a, int b)
{
    return a + b;
}