#include "swap.h"

// 使用引用方式交换两个整数的值
void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}
