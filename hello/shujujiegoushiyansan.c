#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_VERTEX 100
typedef struct ArcNode
{
    int adjvex;
    struct ArcNode *next;
} ArcNode;
typedef struct
{
    char name[50];
    int inDegree;
    ArcNode *firstarc;
} VNode;
typedef struct
{
    VNode vertices[MAX_VERTEX];
    int vexnum, arcnum;
} ALGraph;
int LocateVex(ALGraph *G, char *name)
{
    for (int i = 0; i < G->vexnum; i++)
    {
        if (strcmp(G->vertices[i].name, name) == 0)
            return i;
    }
    return -1;
}
void CreateDG(ALGraph *G)
{
    printf("请输入课程总数和先决条件关系数：");
    scanf("%d %d", &G->vexnum, &G->arcnum);
    printf("请输入各课程名称：\n");
    for (int i = 0; i < G->vexnum; i++)
    {
        scanf("%s", G->vertices[i].name);
        G->vertices[i].inDegree = 0;
        G->vertices[i].firstarc = NULL;
    }
    printf("请输入先决条件关系（先修课程 目标课程）：\n");
    for (int k = 0; k < G->arcnum; k++)
    {
        char v1[50], v2[50];
        scanf("%s %s", v1, v2);
        int i = LocateVex(G, v1);
        int j = LocateVex(G, v2);
        ArcNode *p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = j;
        p->next = G->vertices[i].firstarc;
        G->vertices[i].firstarc = p;
        G->vertices[j].inDegree++;
    }
}
int TopologicalSort(ALGraph *G)
{
    int stack[MAX_VERTEX], top = -1;
    int count = 0;
    int semester[MAX_VERTEX];
    int maxSemester = 0;
    for (int i = 0; i < G->vexnum; i++)
    {
        if (G->vertices[i].inDegree == 0)
            stack[++top] = i;
    }
    memset(semester, 0, sizeof(semester));
    printf("\n===== 教学计划（拓扑排序结果）=====\n");
    printf("课程开出顺序：\n");
    while (top != -1)
    {
        int currentLevel = top + 1;
        int levelCourses[MAX_VERTEX];
        int levelCount = 0;
        for (int t = 0; t < currentLevel; t++)
        {
            levelCourses[t] = stack[t];
        }
        levelCount = currentLevel;
        top = -1;
        for (int t = 0; t < levelCount; t++)
        {
            int j = levelCourses[t];
            count++;
            printf("第%d学期：%s\n", semester[j] + 1, G->vertices[j].name);
            ArcNode *p = G->vertices[j].firstarc;
            while (p != NULL)
            {
                int k = p->adjvex;
                G->vertices[k].inDegree--;
                if (G->vertices[k].inDegree == 0)
                {
                    stack[++top] = k;
                    semester[k] = semester[j] + 1;
                    if (semester[k] + 1 > maxSemester)
                        maxSemester = semester[k] + 1;
                }
                p = p->next;
            }
        }
    }
    if (count < G->vexnum)
    {
        printf("\n图中存在环，无法完成拓扑排序！\n");
        return 0;
    }
    printf("\n最少需要 %d 个学期完成所有课程。\n", maxSemester);
    return 1;
}
int main()
{
    ALGraph G;
    printf("===== 教学计划编制问题 =====\n\n");
    printf("课程信息：\n");
    printf("C1-程序设计基础  C2-离散数学  C3-数据结构\n");
    printf("C4-汇编语言      C5-语言设计与分析  C6-计算机原理\n");
    printf("C7-编译原理      C8-操作系统  C9-高等数学\n");
    printf("C10-线性代数     C11-普通物理  C12-数值分析\n\n");
    G.vexnum = 12;
    G.arcnum = 13;
    char *courseNames[] = {
        "C1-程序设计基础", "C2-离散数学", "C3-数据结构",
        "C4-汇编语言", "C5-语言设计与分析", "C6-计算机原理",
        "C7-编译原理", "C8-操作系统", "C9-高等数学",
        "C10-线性代数", "C11-普通物理", "C12-数值分析"};
    for (int i = 0; i < G.vexnum; i++)
    {
        strcpy(G.vertices[i].name, courseNames[i]);
        G.vertices[i].inDegree = 0;
        G.vertices[i].firstarc = NULL;
    }
    int edges[][2] = {
        {0, 1},  /* C1 -> C2 */
        {0, 2},  /* C1 -> C3 */
        {1, 2},  /* C2 -> C3 */
        {0, 3},  /* C1 -> C4 */
        {2, 4},  /* C3 -> C5 */
        {3, 4},  /* C4 -> C5 */
        {0, 5},  /* C1 -> C6 */
        {2, 6},  /* C3 -> C7 */
        {4, 6},  /* C5 -> C7 */
        {2, 7},  /* C3 -> C8 */
        {5, 7},  /* C6 -> C8 */
        {8, 9},  /* C9 -> C10 */
        {8, 10}, /* C9 -> C11 */
        {0, 11}, /* C1 -> C12 */
        {8, 11}, /* C9 -> C12 */
        {9, 11}  /* C10 -> C12 */
    };
    int edgeCount = 16;
    for (int k = 0; k < edgeCount; k++)
    {
        int i = edges[k][0];
        int j = edges[k][1];
        ArcNode *p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = j;
        p->next = G.vertices[i].firstarc;
        G.vertices[i].firstarc = p;
        G.vertices[j].inDegree++;
    }
    printf("课程关系图的邻接表：\n");
    for (int i = 0; i < G.vexnum; i++)
    {
        printf("%s -> ", G.vertices[i].name);
        ArcNode *p = G.vertices[i].firstarc;
        while (p != NULL)
        {
            printf("%s", G.vertices[p->adjvex].name);
            printf(" -> ");
            p = p->next;
        }
        printf("NULL\n");
    }
    TopologicalSort(&G);
    return 0;
}