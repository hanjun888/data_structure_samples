//Topological Sort
//这份代码的复杂程度在于要把邻接矩阵转换成邻接表
#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
typedef int EdgeType;


//先定义一个邻接矩阵的结构体
typedef struct
{
    int vertex_num;
    int edge_num;
    EdgeType arc[MAXSIZE][MAXSIZE];
    int vertex[MAXSIZE];
}Mat_Graph;

//然后初始化一下这个邻接矩阵的边这个结构体
void initgraph(Mat_Graph *G)
{
    G->vertex_num=14;
    G->edge_num=20;
    for (int i=0;i<G->vertex_num;i++)
    {
        for (int j=0;j<G->vertex_num;j++)
        {
            G->arc[i][j]=0;
        }
    }
    //v0->v4,v5,v11
    G->arc[0][4]=1;
    G->arc[0][5]=1;
    G->arc[0][11]=1;
    //v1->v2,v4,v8
    G->arc[1][2]=1;
    G->arc[1][4]=1;
    G->arc[1][8]=1;
    //v2->v5,v6,v9
    G->arc[2][5]=1;
    G->arc[2][6]=1;
    G->arc[2][9]=1;
    //v3->v2,v13
    G->arc[3][2]=1;
    G->arc[3][13]=1;
    //v4->v7
    G->arc[4][7]=1;
    //v5->v8,v12
    G->arc[5][8]=1;
    G->arc[5][12]=1;
    //v6->v5
    G->arc[6][5]=1;
    //v7

    //v8->v7
    G->arc[8][7]=1;
    //v9->v10,v11
    G->arc[9][10]=1;
    G->arc[9][11]=1;
    //v10->v13
    G->arc[10][13]=1;
    //v11

    //v12->v9
    G->arc[12][9]=1;
    //v13

}

/*邻接表包括表头，一个邻接表可以用一个数组存储表头，表头的总数就是顶点的个数，然后每一个表头相当于一个链表的表头，
后面带着一串链子，可以这么理解，表头是第一列竖着的，第一列的每一个元素都有一条横着的尾巴
*/

//每一行的节点
typedef struct nearnode
{
    int data;
    struct nearnode *next;
}NearNode;

//定义一下表头，就是那个第一列的元素,它的指针域就是指向前面我们定义的每一行节点即可
//表头没用，还多了个数据类型，到时候入栈不方便，这里我就不用了
/*
typedef struct headnearnode{
    int data;
    NearNode *next;
}HearNearNode;
*/

//定义一个数组，存储表头元素，当然这个数组存储的数据类型是HearNearNode这个结构体类别
typedef struct headlist
{
    int node_num;
    NearNode *data;
}HeadList;

//创建邻接表,根据邻接矩阵转换而来
HeadList* create_near_table(Mat_Graph *G)
{
    //先创建一个头表，放第一列的头
    HeadList *L=(HeadList*)malloc(sizeof(HeadList));
    L->node_num=14;
    //然后给这个头的data域分配空间来装表头
    L->data=(NearNode*)malloc(sizeof(NearNode)*L->node_num);
    //每一个表头的data域表示自身的序号
    //每一个表头的next域先指向空，待会指向和他有关系的且序号最小的点
    for (int i=0;i<L->node_num;i++)
    {
        L->data[i].data=i;
        L->data[i].next=NULL;
    }

    //前面的是初始化，现在我们需要让每一个节点的next域来指向节点了
    for (int i=0;i<L->node_num;i++){
        //tail用于跟踪链表尾部
        NearNode *tail=NULL;
        //count用于记录是不是表头的第一个next
        int count=0;
        for (int j=0;j<L->node_num;j++){
            if (G->arc[i][j]==1)
            {
                NearNode *newNode = (NearNode*)malloc(sizeof(NearNode));
                newNode->data = j;
                newNode->next = NULL;
                //是头节点的第一个next就直接用头节点接，不然就用p,q交互的方式接
                //因为头节点的类型和头节点下属的行里面的节点的类型不同
                //一个的数据域是数组，一个的数据域就是装这个节点的序号
                if (count==0)
                {
                    L->data[i].next = newNode;
                    tail = newNode;
                }
                else
                {
                    tail->next = newNode;
                    tail = newNode;
                }
                //在每一行多一个节点之后count就+1
                count++;
            }
        }
    }
    return L;
}

/*需要一个栈来进行去除点的工作，一旦这个点入度为0，那么这个点就可以删除，
这个点删除之后，核桃相关的点的入度要-1，-1之后看那些点的入度为0否，
如果是0，先入栈再出栈*/
//写一个栈的结构体
typedef struct stack
{
    int top;
    int *data;
}Stack;

//init
void initstack(Stack *s,HeadList *HL)
{
    s->top=-1;
    s->data=(int*)malloc(sizeof(int)*(HL->node_num));
}

//push
int  pushstack(Stack *s,int nn,HeadList *HL)
{
    if (s->top==HL->node_num-1){
        printf("The stack is full\n");
        return 0;
    }
    s->top++;
    s->data[s->top]=nn;
    return 1;
}

//pop
int popstack(Stack *s,int *nn)
{
    if (s->top==-1){
        printf("The stack is empty\n");
        return 0;
    }
    //用地址去接栈顶元素
    *nn = s->data[s->top];
    s->top--;
    return 1;
}

//topological achieve
/*
The right order is push v0,v1,v3
Then pop v3
Then pop v1
Then push v2
Then pop v2
Then push v6
Then pop v6
Then pop v0
balabala
*/
void topological(HeadList *HL,Stack *s,Mat_Graph *G)
{
    //先根据邻接矩阵统计一下每个点的入度
    int in_degree[HL->node_num];
    for (int i=0;i<HL->node_num;i++)
    {
        in_degree[i]=0;
    }
    for (int i=0;i<HL->node_num;i++)
    {
        for (int j=0;j<HL->node_num;j++)
        {
            if (G->arc[i][j]==1)
            {
                in_degree[j]++;
            }
        }
    }

    //如果某个点的入度为0,那么这个点就需要入栈
    for (int i=0;i<HL->node_num;i++)
    {
        //如果这个点入度为0，那么先把这个点入栈
        if (in_degree[i]==0)
        {
            pushstack(s,i,HL);
        }
    }
    printf("The stack now is:\n");
    //看一下栈里面都有哪些元素
    for (int i=0;i<=s->top;i++)
    {
        printf("%d \n",s->data[i]);
    }

    //每次出栈之后，邻接表和in_degree都要更新一下
    printf("The topological sequence is :\n");
    //in_degree代表入度，邻接表代表出度，pop之后只改变相关点的入度，不影响出度，所以不需要修改邻接表
    while(s->top!=-1)
    {
        int e;
        popstack(s,&e);
        printf("V%d -> ",e);
        
        // 修正：遍历邻接表，不破坏结构
        NearNode *current = HL->data[e].next;
        while(current != NULL)
        {
            in_degree[current->data]--;
            if (in_degree[current->data] == 0)
            {
                pushstack(s, current->data, HL);
            }
            current = current->next;
        }
    }
    printf("END\n");
}

int main(int argc,char const *argv[])
{
    Mat_Graph G;
    //G是存的邻接矩阵
    initgraph(&G);
    //HL存的是邻接表
    HeadList *HL=create_near_table(&G);
    Stack s;
    initstack(&s,HL);
    //execute topological function
    topological(HL,&s,&G);
    return 0;
}
