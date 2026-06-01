//广度优先
//深度优先算法搜索
//类似于树那一章讲的层序遍历法，所以需要有一个和求深度类似的操作，反正就是入队出队
#include<stdio.h>
#include<stdlib.h>

typedef char VertexType;
typedef int EdgeType;
#define MAXSIZE 100
//图用邻接矩阵表示
typedef struct{
    //点
    VertexType vertex[MAXSIZE];
    //边
    EdgeType arc[MAXSIZE][MAXSIZE];
    //点数
    int vertex_num;
    //边数
    int edge_num;
}Mat_Grgh;

//构建一个队列用来存储需要访问但是还没有访问的节点，还可以用一个count来记录这一层是否遍历完了
typedef struct queue{
    int queueNode[MAXSIZE];
    int front;
    int rear;
}Queue;

//初始化队列
void initQueue(Queue *queue){
    queue->front=0;
    queue->rear=0;
}

int visited[MAXSIZE];
void create_Graph(Mat_Grgh *G){
    G->vertex_num=9;
    G->edge_num=15;
    G->vertex[0]='A';
    G->vertex[1]='B';
    G->vertex[2]='C';
    G->vertex[3]='D';
    G->vertex[4]='E';
    G->vertex[5]='F';
    G->vertex[6]='G';
    G->vertex[7]='H';
    G->vertex[8]='I';
    for (int i=0;i<G->vertex_num;i++){
        for (int j=0;j<G->vertex_num;j++){
            G->arc[i][j]=0;
        }
    }
    //AB AF
    G->arc[0][1]=1;
    G->arc[0][5]=1;
    //BC BG BI
    G->arc[1][2]=1;
    G->arc[1][6]=1;
    G->arc[1][8]=1;
    //CD CI
    G->arc[2][3]=1;
    G->arc[2][8]=1;
    //DE DG DH DI
    G->arc[3][4]=1;
    G->arc[3][6]=1;
    G->arc[3][7]=1;
    G->arc[3][8]=1;
    //EF EH
    G->arc[4][5]=1;
    G->arc[4][7]=1;
    //FG
    G->arc[5][6]=1;
    //GH
    G->arc[6][7]=1;
    //构建对称矩阵
    for (int i=0;i<G->vertex_num;i++){
        for (int j=0;j<i;j++){
            G->arc[i][j]=G->arc[j][i];
        }
    }
    //初始化一下被遍历的点都为0
    for (int i=0;i<G->vertex_num;i++){
        visited[i]=0;
    }
}

//构建一个广度优先搜素算法
//另外此处我们就不写入队出队的函数了，反正是队头队尾来指明，没有明确地删除某个节点里面的内容啥的，没有free某某某
//还有就是，这里没有递归，直接就是循环实现
void bfs(Mat_Grgh G,Queue queue,int i){
    visited[i]=1;
    printf("%c\n",G.vertex[i]);
    queue.queueNode[queue.rear]=i;
    queue.rear++;
    while(queue.rear!=queue.front){
        i=queue.queueNode[queue.front];
        queue.front++;
        for (int j=0;j<G.vertex_num;j++){
            if (G.arc[i][j]==1 && visited[j]==0){
                //标记为访问过
                visited[j]=1;
                //输出
                printf("%c \n",G.vertex[j]);
                //入队
                queue.queueNode[queue.rear]=j;
                queue.rear++;
            }
        }
    }
}

//主函数
int main(int argc, char const *argv[]){
    Mat_Grgh G;
    create_Graph(&G);
    Queue queue;
    initQueue(&queue);
    int i=0;
    for (int i=0;i<G.vertex_num;i++){
        for (int j=0;j<G.vertex_num;j++){
            printf("%d ",G.arc[i][j]);
        }
        printf("\n");
    }
    //初始化一下遍历的点，每一个点都没有遍历
    for (int i=0;i<G.vertex_num;i++){
        visited[i]=0;
    }
    bfs(G,queue,i);
    return 0;
}