#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

const int MAX_MEMBERS = 100;
const int MAX_SCORES = 20;
const int MAX_COURSES = 10;

class Person
{
protected:
    string name;
    int age;

public:
    Person(string n, int a) : name(n), age(a) {}
    virtual ~Person() {}
    virtual void display() = 0;
    string getName() { return name; }
    virtual string getType() = 0;
};

class Student : public Person
{
private:
    string studentId;
    double scores[MAX_SCORES];
    int scoreCount;

public:
    Student(string n, int a, string id) : Person(n, a), studentId(id), scoreCount(0) {}

    void addScore(double score)
    {
        if (scoreCount >= MAX_SCORES)
        {
            cout << "成绩已满，无法添加" << endl;
            return;
        }
        scores[scoreCount] = score;
        scoreCount++;
        cout << "成绩添加成功!" << endl;
    }

    double getAverage()
    {
        if (scoreCount == 0)
            return 0;
        double sum = 0;
        for (int i = 0; i < scoreCount; i++)
            sum += scores[i];
        return sum / scoreCount;
    }

    void showScores()
    {
        if (scoreCount == 0)
        {
            cout << "暂无成绩记录" << endl;
            return;
        }
        cout << "成绩列表: ";
        for (int i = 0; i < scoreCount; i++)
        {
            if (i > 0)
                cout << ", ";
            cout << scores[i];
        }
        cout << endl;
        cout << "平均分: " << getAverage() << endl;
    }

    void display() override
    {
        cout << "[学生] 姓名: " << name << ", 年龄: " << age
             << ", 学号: " << studentId
             << ", 平均分: " << getAverage() << endl;
    }

    string getType() override { return "student"; }
};

class Teacher : public Person
{
private:
    string teacherId;
    string courses[MAX_COURSES];
    int courseCount;

public:
    Teacher(string n, int a, string id) : Person(n, a), teacherId(id), courseCount(0) {}

    void addCourse(string course)
    {
        if (courseCount >= MAX_COURSES)
        {
            cout << "课程已满，无法添加" << endl;
            return;
        }
        courses[courseCount] = course;
        courseCount++;
        cout << "课程添加成功!" << endl;
    }

    void showCourses()
    {
        if (courseCount == 0)
        {
            cout << "暂无课程安排" << endl;
            return;
        }
        cout << "课程列表: ";
        for (int i = 0; i < courseCount; i++)
        {
            if (i > 0)
                cout << ", ";
            cout << courses[i];
        }
        cout << endl;
    }

    void display() override
    {
        cout << "[教师] 姓名: " << name << ", 年龄: " << age
             << ", 编号: " << teacherId
             << ", 课程数: " << courseCount << endl;
    }

    string getType() override { return "teacher"; }
};

class School
{
private:
    Person *members[MAX_MEMBERS];
    int count;

public:
    School() : count(0) {}

    ~School()
    {
        for (int i = 0; i < count; i++)
            delete members[i];
    }

    void addMember(Person *p)
    {
        if (count >= MAX_MEMBERS)
        {
            cout << "成员已满，无法添加" << endl;
            delete p;
            return;
        }
        members[count] = p;
        count++;
        cout << "添加成功!" << endl;
    }

    bool removeByName(string name)
    {
        for (int i = 0; i < count; i++)
        {
            if (members[i]->getName() == name)
            {
                delete members[i];
                for (int j = i; j < count - 1; j++)
                    members[j] = members[j + 1];
                count--;
                cout << "删除成功!" << endl;
                return true;
            }
        }
        cout << "未找到该成员" << endl;
        return false;
    }

    Person *findByName(string name)
    {
        for (int i = 0; i < count; i++)
        {
            if (members[i]->getName() == name)
                return members[i];
        }
        return nullptr;
    }

    void showAll()
    {
        if (count == 0)
        {
            cout << "学校暂无成员" << endl;
            return;
        }
        cout << "===== 学校成员列表 =====" << endl;
        for (int i = 0; i < count; i++)
        {
            cout << i + 1 << ". ";
            members[i]->display();
        }
        cout << "========================" << endl;
    }
};

void showMenu()
{
    cout << endl;
    cout << "========== 学校管理系统 ==========" << endl;
    cout << "  1. 添加学生" << endl;
    cout << "  2. 添加教师" << endl;
    cout << "  3. 删除成员" << endl;
    cout << "  4. 查找成员" << endl;
    cout << "  5. 添加学生成绩" << endl;
    cout << "  6. 查看学生成绩" << endl;
    cout << "  7. 添加教师课程" << endl;
    cout << "  8. 查看教师课程" << endl;
    cout << "  9. 显示全部成员" << endl;
    cout << "  0. 退出" << endl;
    cout << "==================================" << endl;
    cout << "请选择: ";
}

int main()
{
    School school;
    int choice;

    while (true)
    {
        system("cls");
        showMenu();
        cin >> choice;
        cout << endl;

        if (choice == 1)
        {
            string name, id;
            int age;
            cout << "请输入姓名: ";
            cin >> name;
            cout << "请输入年龄: ";
            cin >> age;
            cout << "请输入学号: ";
            cin >> id;
            school.addMember(new Student(name, age, id));
        }
        else if (choice == 2)
        {
            string name, id;
            int age;
            cout << "请输入姓名: ";
            cin >> name;
            cout << "请输入年龄: ";
            cin >> age;
            cout << "请输入编号: ";
            cin >> id;
            school.addMember(new Teacher(name, age, id));
        }
        else if (choice == 3)
        {
            string name;
            cout << "请输入要删除的成员姓名: ";
            cin >> name;
            school.removeByName(name);
        }
        else if (choice == 4)
        {
            string name;
            cout << "请输入要查找的成员姓名: ";
            cin >> name;
            Person *p = school.findByName(name);
            if (p)
                p->display();
            else
                cout << "未找到该成员" << endl;
        }
        else if (choice == 5)
        {
            string name;
            double score;
            cout << "请输入学生姓名: ";
            cin >> name;
            Person *p = school.findByName(name);
            if (p && p->getType() == "student")
            {
                cout << "请输入成绩: ";
                cin >> score;
                ((Student *)p)->addScore(score);
            }
            else
            {
                cout << "未找到该学生" << endl;
            }
        }
        else if (choice == 6)
        {
            string name;
            cout << "请输入学生姓名: ";
            cin >> name;
            Person *p = school.findByName(name);
            if (p && p->getType() == "student")
                ((Student *)p)->showScores();
            else
                cout << "未找到该学生" << endl;
        }
        else if (choice == 7)
        {
            string name, course;
            cout << "请输入教师姓名: ";
            cin >> name;
            Person *p = school.findByName(name);
            if (p && p->getType() == "teacher")
            {
                cout << "请输入课程名称: ";
                cin >> course;
                ((Teacher *)p)->addCourse(course);
            }
            else
            {
                cout << "未找到该教师" << endl;
            }
        }
        else if (choice == 8)
        {
            string name;
            cout << "请输入教师姓名: ";
            cin >> name;
            Person *p = school.findByName(name);
            if (p && p->getType() == "teacher")
                ((Teacher *)p)->showCourses();
            else
                cout << "未找到该教师" << endl;
        }
        else if (choice == 9)
        {
            school.showAll();
        }
        else if (choice == 0)
        {
            cout << "退出系统，再见!" << endl;
            break;
        }
        else
        {
            cout << "无效选择，请重新输入" << endl;
        }

        cout << endl << "按回车键继续...";
        cin.ignore();
        cin.get();
    }

    return 0;
}
