#include <iostream>
#include <string>
using namespace std;
class student
{
private:
    string name;
    int number;

public:
    void setstu()
    {
        cout << "请输入学生姓名" << endl;
        cin >> name;
        cout << "请输入学生学号：" << endl;
        cin >> number;
    }
    void showsstudent()
    {
        cout << "学生姓名:" << name << endl;
        cout << "学生学号:" << number << endl;
    }
};
int main()
{
    student stu1;
    stu1.setstu();
    stu1.showsstudent();
}