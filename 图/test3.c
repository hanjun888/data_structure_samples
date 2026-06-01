#include<stdio.h>
#include<stdlib.h>

#define MAXSIZE 100
#define MAX 0x7fffffff
typedef char VertexType;
typedef int EdgeType;

typedef struct{
    VertexType vertex[MAXSIZE];
    EdgeType arc[MAXSIZE][MAXSIZE];
    int edge_num;
    int vertex_num;
}Mat_Grgh;

void create_gragh(Mat_Grgh *G){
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
            if (i==j){
                G->arc[i][j]=0;
            }
            else{
                G->arc[i][j]=MAX;
            }
        }
    }
    //AB AF
    G->arc[0][1]=10;
    G->arc[0][5]=11;
    //BC BG BI
    G->arc[1][2]=18;
    G->arc[1][6]=16;
    G->arc[1][8]=12;
    //CD CI
    G->arc[2][3]=22;
    G->arc[2][8]=8;
    //DE DG DH DI
    G->arc[3][4]=20;
    G->arc[3][6]=24;
    G->arc[3][7]=16;
    G->arc[3][8]=21;
    //EF EH
    G->arc[4][5]=26;
    G->arc[4][7]=7;
    //FG
    G->arc[5][6]=17;
    //GH
    G->arc[6][7]=19;
    //构建对称矩阵
    for (int i=0;i<G->vertex_num;i++){
        for (int j=0;j<i;j++){
            G->arc[i][j]=G->arc[j][i];
        }
    }
}


void prim(Mat_Grgh *G){
    int i,j,k;
    int MIN;
    int weight[MAXSIZE];
    int vex_index[MAXSIZE];
    weight[0]=0;
    vex_index[0]=0;
    for (int i=0;i<G->vertex_num;i++){
        weight[i]=G->arc[0][i];
        vex_index[i]=0;
    }
    //N个顶点，最小生成树的话需要的边只需要N-1条
    for (int i=0;i<G->vertex_num-1;i++){
        MIN=MAX;
        j=0;
        k=0;
        while(j<G->vertex_num){
            if (weight[j]!=0 && weight[j]<MIN){
                MIN=weight[j];
                k=j;
            }
            j++;
        }
        //printf("(%d , %d )\n", vex_index[k], k);
        printf("(%c ,%c )\n",G->vertex[vex_index[k]],G->vertex[k]);
        weight[k]=0;
        //我们只要最小的边，所以weight[j]不断用更小的边去覆盖之前的就行，当然也可以用集合，只不过这个不是python,要自己定义集合，不方便
        for (int j=0;j<G->vertex_num;j++){
            if (weight[j]!=0 &&G->arc[k][j]<weight[j]){
                weight[j]=G->arc[k][j];
                vex_index[j]=k;
            }
        }
    }
    
}

int main(int argc,char const *argv[]){
    Mat_Grgh G;
    create_gragh(&G);
    
    prim(&G);
    return 0;
}