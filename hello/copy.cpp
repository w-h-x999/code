#include <iostream>
#include <string>
using namespace std;
class Person
{
public:
    int age;
    int *height;
    Person()
    {
        cout << "无参构造函数调用！" << endl;
    }
    Person(int a, int h)
    {
        age = a;
        height = new int(h);
        cout << "有参构造函数调用！" << endl;
    }
    Person(const Person &p)
    {
        age = p.age;
        height = new int(*p.height);
        cout << "拷贝构造函数调用！" << endl;
    }
    ~Person()
    {
        if (height != NULL)
        {
            delete height;
            height = NULL;
        }
        cout << "析构函数调用！" << endl;
    }
};
void test01()
{
    Person p1(10, 180);
    Person p2(p1);
}
int main()
{
    test01();

    system("pause");
    return 0;
}