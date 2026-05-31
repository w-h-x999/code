#include <iostream>
#include <string>
#include <ctime>
using namespace std;

struct student
{
    string name;
    int score;
};
struct teacher
{
    string name;
    struct student stu[5];
};
void fuzhi(struct teacher *t, int len)
{
    srand((unsigned int)time(NULL));
    string Seed = "ABCDE";
    for (int i = 0; i < len; i++)
    {
        t[i].name = "Teacher_";
        t[i].name += Seed[i];
        for (int j = 0; j < 5; j++)
        {
            t[i].stu[j].name = "student_";
            t[i].stu[j].name += Seed[j];
            t[i].stu[j].score = rand() % 101;
        }
    }
}
void print(struct teacher *t, int len)
{
    for (int i = 0; i < len; i++)
    {
        cout << "老师姓名: " << t[i].name << endl;
        for (int j = 0; j < 5; j++)
        {
            cout << "\t学生姓名: " << t[i].stu[j].name << "  学生的成绩: " << t[i].stu[j].score << endl;
        }
    }
}
int main()
{
    struct teacher t[3];
    int len = sizeof(t) / sizeof(t[0]);
    fuzhi(t, len);
    print(t, len);
    return 0;
}