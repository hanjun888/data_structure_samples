//深度优先算法搜索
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
//递归的方式深度优先搜索
void dfs(Mat_Grgh G,int i){
    visited[i]=1;
    printf("%c\n",G.vertex[i]);
    for (int j=0;j<G.vertex_num;j++){
        if (G.arc[i][j]==1 && visited[j]==0){
            dfs(G,j);
        }
    }
}
int main(int argc,char const *argv[]){
    Mat_Grgh G;
    create_Graph(&G);
    
    for (int i=0;i<G.vertex_num;i++){
        for (int j=0;j<G.vertex_num;j++){
            printf("%d ",G.arc[i][j]);
        }
        printf("\n");
    }
    int i=0;
    dfs(G,i);
    return 0;
}