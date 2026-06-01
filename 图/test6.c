//floyd algrithm
#include<stdio.h>
#include<stdlib.h>

typedef int VertexType;
typedef int EdgeType;
#define MAXSIZE 100
#define MAXEDGE 200
#define MAX 0x10000



typedef struct{
    VertexType vertex[MAXSIZE];
    EdgeType arc[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}Mat_Graph;


void createGraph(Mat_Graph *G){
    G->vertex_num=9;
    G->edge_num=16;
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
    //v0-v1,v0-v2
    G->arc[0][1]=1;
    G->arc[0][2]=5;
    //v1-v2,v1-v3,v1-v4
    G->arc[1][2]=3;
    G->arc[1][3]=7;
    G->arc[1][4]=5;
    //v2-v4,v2-v5
    G->arc[2][4]=1;
    G->arc[2][5]=7;
    //v3-v4,v3-v6
    G->arc[3][4]=2;
    G->arc[3][6]=3;
    //v4-v5,v4-v6,v4-v7
    G->arc[4][5]=3;
    G->arc[4][6]=6;
    G->arc[4][7]=9;
    //v5-v7
    G->arc[5][7]=5;
    //v6-v7,v6-v8
    G->arc[6][7]=2;
    G->arc[6][8]=7;
    //v7-v8
    G->arc[7][8]=4;
    for (int i=0;i<G->vertex_num;i++){
        for (int j=0;j<i;j++){
            G->arc[i][j]=G->arc[j][i];
        }
    }
}

void floyd(Mat_Graph *G){
    int path[MAXSIZE][MAXSIZE];
    int distance[MAXSIZE][MAXSIZE];
    //初始化一下D矩阵和P矩阵
    for (int i=0;i<G->vertex_num;i++){
        for (int j=0;j<G->vertex_num;j++){
            distance[i][j]=G->arc[i][j];
            path[i][j]=j;
        }
    }
    //j:起始顶点    i:中转顶点      k:终止顶点
    for (int i=0;i<G->vertex_num;i++){
        for (int j=0;j<G->vertex_num;j++){
            for (int k=0;k<G->vertex_num;k++){
                if (distance[j][k]>distance[j][i]+distance[i][k]){
                    distance[j][k]=distance[j][i]+distance[i][k];
                    path[j][k]=path[j][i];
                }
            }
        }
    }
    int k;
    for (int i=0;i<G->vertex_num;i++){
        for (int j=i+1;j<G->vertex_num;j++){
            printf("V%d->V%d weight:%d ",i,j,distance[i][j]);
            k=path[i][j];
            printf("path:V%d",i);
            //k不等于j就是中间点，一直输出中间点直到终点，相当于输出路径
            while(k!=j){
                printf("->V%d",k);
                k=path[k][j];
            }
            printf("->V%d\n",j);
        }
        printf("\n");
    }
}



int main(int argc,char const *argv[]){
    Mat_Graph G;
    createGraph(&G);
    floyd(&G);
    return 0;
}