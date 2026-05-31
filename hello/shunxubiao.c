/*#include <stdio.h>
#define MAX 100
typedef struct SqList
{
    int length;
    int data[MAX];
} SqList;
int CreateList(SqList *L, int n)
{
    if (n > MAX)
    {
        printf("输入元素过多！\n");
        return 0;
    }
    L->length = n;
    printf("请输入%d个整数：", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &L->data[i]);
    }
    return 1;
}
int ListInsert(SqList *L, int i, int e)
{
    if (i < 1 || i > L->length || L->length >= MAX)
    {
        printf("插入位置不合法或表已满！\n");
        return 0;
    }
    for (int j = L->length; j >= i; j--)
    {
        L->data[j] = L->data[j - 1];
    }
    L->data[i - 1] = e;
    L->length++;
    return 1;
}
int DeleteList(SqList *L, int i)
{
    if (i < 1 || i > L->length)
    {
        printf("删除位置不合法！\n");
        return 0;
    }
    for (int j = i; j < L->length; j++)
    {
        L->data[j - 1] = L->data[j];
    }
    L->length--;
    return 1;
}
void PrintList(SqList *L)
{
    for (int i = 0; i < L->length; i++)
    {
        printf("%d  ", L->data[i]);
    }
    printf("\n");
}
int main()
{
    SqList L;
    int i, n, e;
    printf("请输入元素的个数n:");
    scanf("%d", &n);
    CreateList(&L, n);
    PrintList(&L);
    printf("请输入插入的位置i和元素e:");
    scanf("%d%d", &i, &e);
    if (ListInsert(&L, i, e))
    {
        printf("插入后的顺序表：\n");
        PrintList(&L);
    }
    printf("请输入删除的位置i:");
    scanf("%d", &i);
    if (DeleteList(&L, i))
    {
        printf("删除后的顺序表：\n");
        PrintList(&L);
    }
    return 0;
}*/
#include <stdio.h>
#define MAX 100
typedef struct
{
    int data[MAX];
    int length;
} SqList;
int CreateList(SqList *L, int n)
{
    if (n > MAX)
    {
        printf("输入元素过多！\n");
        return 0;
    }
    L->length = n;
    printf("请输入%d个元素", n);
    for (int i = 0; i < L->length; i++)
    {
        scanf("%d", &L->data[i]);
    }
    return 1;
}
int ListInsert(SqList *L, int i, int e)
{
    if (i < 1 || i > L->length || L->length >= MAX)
    {
        printf("插入位置已满或顺序表已满！\n");
        return 0;
    }
    for (int j = L->length; j >= i; j--)
    {
        L->data[j] = L->data[j - 1];
    }
    L->data[i - 1] = e;
    L->length++;
    return 1;
}
int DeleteList(SqList *L, int i)
{
    if (i < 1 || i > L->length)
    {
        printf("删除位置不合法！\n");
        return 0;
    }
    for (int j = i; j < L->length; j++)
    {
        L->data[j - 1] = L->data[j];
    }
    L->length--;
    return 1;
}
void PrintList(SqList *L)
{
    for (int i = 0; i < L->length; i++)
    {
        printf("%d  ", L->data[i]);
    }
    printf("\n");
}
int main()
{
    SqList L;
    int i, n, e;
    printf("请输入元素的个数n:");
    scanf("%d", &n);
    CreateList(&L, n);
    PrintList(&L);
    printf("请输入插入的位置i和元素e:");
    scanf("%d%d", &i, &e);
    if (ListInsert(&L, i, e))
    {
        printf("插入后的顺序表:");
        PrintList(&L);
    }
    printf("请输入删除的位置i:");
    scanf("%d", &i);
    if (DeleteList(&L, i))
    {
        printf("删除后的顺序表:");
        PrintList(&L);
    }
    return 0;
}