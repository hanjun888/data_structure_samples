//critical path
//here I would copy the code created by XunGe

#include <stdio.h>
#include <stdlib.h>

typedef int VertextType;
typedef int EdgeType;

#define MAXSIZE 100
#define MAX 0x7fffffff
//near matrix
typedef struct
{
    VertextType vertex[MAXSIZE];
    EdgeType arc[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}Mat_Graph;
//near table 
typedef struct EdgeNode
{
    int edge_vex;
    int weight;
    struct EdgeNode* next;
}EdgeNode;
//near table head
typedef struct VertextNode
{
    int in;
    VertextType data;
    EdgeNode* head;
}VertextNode;
//near table head array
typedef VertextNode Adj_List[MAXSIZE];
//放邻接表的表头，里面有节点数，边数
typedef struct
{
    Adj_List adj_list;
    int vertex_num;
    int edge_num;
}Adj_Graph;
//把这个指针取一个别名，有点麻烦，不如我自己写的test7
typedef Adj_Graph* Adj_List_Graph;

void create_graph(Mat_Graph *G){
    G->vertex_num=10;
    G->edge_num=13;

    for (int i=0;i<G->vertex_num;i++){
        G->vertex[i]=i;
    }

    for (int i=0;i<G->vertex_num;i++){
        for (int j=0;j<G->vertex_num;j++){
            if (i==j){
                G->arc[i][j]=0;
            }
            else{
                G->arc[i][j]=MAX;
            }
        }
    }

    G->arc[0][1]=3;
    G->arc[0][2]=4;
    
    G->arc[1][3]=5;
    G->arc[1][4]=6;

    G->arc[2][3]=8;
    G->arc[2][5]=7;

    G->arc[3][4]=3;

    G->arc[4][6]=9;
    G->arc[4][7]=4;

    G->arc[5][7]=6;

    G->arc[6][9]=2;
    G->arc[7][8]=5;

    G->arc[8][9]=3;
}

//创建一下邻接矩阵，把数据存进去
void create_adj_graph(Mat_Graph G,Adj_List_Graph* ALG){
    EdgeNode *e;
    *ALG = (Adj_List_Graph)malloc(sizeof(Adj_Graph));
    (*ALG)->vertex_num=G.vertex_num;
    (*ALG)->edge_num=G.edge_num;

    for (int i=0;i<G.vertex_num;i++){
        (*ALG)->adj_list[i].in=0;
        (*ALG)->adj_list[i].data=G.vertex[i];
        (*ALG)->adj_list[i].head=NULL;
    }

    //对邻接表头节点进行操作
    for (int i=0;i<G.vertex_num;i++){
        for (int j=0;j<G.vertex_num;j++){
            if (G.arc[i][j]!=0 && G.arc[i][j]<MAX){
                //新的指针e是指向EdgeNode类型的指针，包括自己的节点序号，出度对应的边的权重，出度对应的那个终点的序号
                //启点i，终点j
                e=(EdgeNode*)malloc(sizeof(EdgeNode));
                //注意，这里的EdgeNode是这样的，edge_vex代表边的终点，weight代表边的长度
                e->edge_vex=j;
                e->weight=G.arc[i][j];
                e->next=(*ALG)->adj_list[i].head;
                (*ALG)->adj_list[i].head=e;
                //终点的入度加1，没问题
                (*ALG)->adj_list[j].in++;
            }
        }
    }
}

void critical_path(Adj_List_Graph ALG){
    EdgeNode *e;
    int top=-1;
    int top2=-1;
    //第一个栈的功能和test7一样，是拓扑排序的，
    int stack[MAXSIZE];
    int stack2[MAXSIZE];
    int etv[MAXSIZE];
    int ltv[MAXSIZE];
    int curr;
    int k;
    //如果某个点的入度是0，那么这个点就入栈
    for (int i=0;i<ALG->vertex_num;i++){
        if (ALG->adj_list[i].in==0){
            top++;
            stack[top]=i;
        }
    }

    for (int i=0;i<ALG->vertex_num;i++){
        etv[i]=0;
    }

    while(top!=-1){
        curr=stack[top];
        top--;
        printf("V%d -> ",ALG->adj_list[curr].data);
        top2++;
        stack2[top2]=curr;

        e=ALG->adj_list[curr].head;

        while(e!=NULL){
            k=e->edge_vex;
            ALG->adj_list[k].in--;
            //
            if (ALG->adj_list[k].in==0){
                top++;
                stack[top]=k;
            }

            if (etv[curr]+e->weight>etv[k]){
                etv[k]=etv[curr]+e->weight;
            }
            e=e->next;
        }
    }
    printf("End\n");

    printf("etv:");

    for (int i=0;i<ALG->vertex_num;i++){
        printf("%d -> ",etv[i]);
    }
    printf("End\n");

    for (int i=0;i<ALG->vertex_num;i++){
        ltv[i]=etv[ALG->vertex_num-1];

    }

    while(top2!=-1){
        curr=stack2[top2];
        top2--;

        e=ALG->adj_list[curr].head;
        while(e!=NULL){
            k=e->edge_vex;
            //e->weight没毛病，因为e->edge_vex是那条边的终点，curr则是边的起点
            if (ltv[k]-e->weight<ltv[curr]){
                ltv[curr]=ltv[k]-e->weight;
            }

            e=e->next;
        }
    }

    printf("ltv:");

    for (int i=0;i<ALG->vertex_num;i++){
        printf("%d -> ",ltv[i]);
    }
    printf("End\n");

    for (int i=0;i<ALG->vertex_num;++i){
        if (etv[i]==ltv[i]){
            printf("V%d -> ",i);
        }
    }
}

int main(int argc, char const *argv[])
{
    Mat_Graph G;
    Adj_List_Graph ALG;
    create_graph(&G);
    create_adj_graph(G, &ALG);
    critical_path(ALG);
    return 0;
}