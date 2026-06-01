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
//这里直接用数组作为集合，边是最小又不在一个集合的直接让这两个集合做一个并集
void cruskal(Mat_Grgh *G){
    
    int edge[G->edge_num][3];
    
    int i=0;
    for (int j=0;j<G->vertex_num;j++){
        for (int k=j;k<G->vertex_num;k++){
                //printf("%d ",G->arc[j][k]);
            if (G->arc[j][k]!=0 && G->arc[j][k]!=MAX){
                edge[i][0]=j;
                edge[i][1]=k;
                edge[i][2]=G->arc[j][k];
                i++;
            }
        }
        //printf("\n");
    }



    printf("The edge elems are:\n");
    for (int i=0;i<G->edge_num;i++){
        for (int j=0;j<3;j++){
            printf("%d ",edge[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    printf("\n");
    //定义集合，集合的第一列代表某个点，第二列代表某个点所在的集合
    int assemble[G->vertex_num];
    for (int i=0;i<G->vertex_num;i++){
        assemble[i]=i;
    }
   

    //记录一下已经添加了的边的个数
    int count=1;
    while (count<G->vertex_num){
        int k;
        int min=MAX;
        //在加每一条边之前，先找到最小的边，之前用过的边我们直接标记为0，这样就行了
        for (int j=0;j<G->edge_num;j++){
            if (min>edge[j][2] && edge[j][2]!=0){
                min=edge[j][2];
                k=j;
            }
        }
        if (assemble[edge[k][0]]!=assemble[edge[k][1]]){
            //int father=assemble[edge[k][0]];
            //if (father>assemble[edge[k][1]]){
            //    father=assemble[edge[k][1]];
            //}
            printf("k is:%d \n",k);
            printf("The min and right edge is:%d %d\n",edge[k][0],edge[k][1]);
            printf("The min and right edge is:%c %c\n",G->vertex[edge[k][0]],G->vertex[edge[k][1]]);
            //assemble[edge[k][0]]=edge[k][0];
            int old = assemble[edge[k][1]];
            int new = assemble[edge[k][0]];
            //我称之为老爹换新爹，所有的儿子里面，只要老爹是这个的儿子，都换成新爹，哈哈哈
            for(int t=0;t<G->vertex_num;t++)
            {
                if(assemble[t] == old)
                {
                    assemble[t] = new;
                }
            }
            //assemble[edge[k][1]]=assemble[edge[k][0]];
            edge[k][2]=0;
            count++;
        }
        else{
            edge[k][2]=0;
        }

        for (int m=0;m<G->vertex_num;m++){
            printf("%df%d ",m,assemble[m]);
        }
        printf("\n");
    
       
        
    }
    /*
    for (int i=0;i<G->vertex_num;i++){
        printf("%d, %d\n",i,assemble[i]);
    }
    */
}

int main(int argc,char const *argv[]){
    Mat_Grgh G;
    create_gragh(&G);
    for (int i=0;i<G.vertex_num;i++){
        for (int j=0;j<G.vertex_num;j++){
            printf("%d ",G.arc[i][j]);
        }
        printf("\n");
    }
    
    cruskal(&G);
    return 0;
}