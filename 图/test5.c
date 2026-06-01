//dijstra algorithm
//if your want to reverse the output points,just create a stack to include these points
#include<stdio.h>
#include<stdlib.h>

#define MAXSIZE 100
typedef char VertexType;
typedef int EdgeType;

#define MAX 10000

typedef struct{
    int edge_num;
    int vertex_num;
    EdgeType arc[MAXSIZE][MAXSIZE];
    VertexType vertex[MAXSIZE];
}Mat_Grph;
//创建数据表，邻接矩阵和路径之间的距离也要表示
void create_grph(Mat_Grph *G){
    G->edge_num=16;
    G->vertex_num=9;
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

void dijkstra(Mat_Grph *G){
    //定义一下备用的数组，竖着的下标是终点，横着的下标代表的是标志位，出发点和上一个节点
    int arr[G->vertex_num][3];
    //初始化一下
    for (int i=0;i<G->vertex_num;i++){
        arr[i][0]=0;
        arr[i][1]=MAX;
        arr[i][2]=G->vertex_num;
    }
    for (int i=0;i<G->vertex_num;i++){
        for (int j=0;j<3;j++){
            printf("%d ",arr[i][j]);
        }
        printf("\n");
    }
    //先把第一个节点初始化一下,写出距离
    arr[0][1]=0;
    //现在开始寻找所有节点里面到出发点距离最小的值，然后打上标记，
    //之后再看被标记的节点的相邻节点的路径距离，如果更小就更新
    while(arr[8][0]==0){
        int m=MAX;
        int k;
        for (int i=0;i<G->vertex_num;i++){
            //注意，不但要找边长最小的，还要满足这个边的标志位为0，标志位为1的我们不比较
            if (m>arr[i][1] && arr[i][0]==0){
                //k用来标记最小的值所在的位置，是第几个节点
                m = arr[i][1];
                k=i;
            }

        }
        
        //距离最小就做标记
        printf("up k is:%d\n",k);
        arr[k][0]=1;
        printf("arr[i][j] are:\n");
        for (int i=0;i<G->vertex_num;i++){
            for (int j=0;j<3;j++){
                printf("%d ",arr[i][j]);
            }
            printf("\n");
        }
        //这一段需要注意
        
        for (int i=0;i<G->vertex_num;i++){
            if (G->arc[k][i]!=MAX && G->arc[k][i]!=0){
                //这个加了标记的点可达的地方，如果路径更小的话，就更新一下
                
                if ((arr[k][1]+G->arc[k][i])<arr[i][1]){

                    printf("k is:%d\n",k);
                    printf("arr[k][1] and G->arc[k][i] and arr[i][1]: %d %d %d\n",arr[k][1],G->arc[k][i],arr[i][1]);
                    arr[i][1]=(arr[k][1]+G->arc[k][i]);
                    //前驱节点记得更新一下
                    arr[i][2]=k;
                }
            }

        }
        printf("\n");
    }
    int node=8;
    printf("The path reverse is:\n");
    printf("%d \n",node);
    while(node!=0){
        node=arr[node][2];
        printf("%d \n",node);
    }
}

//主函数
int main(int argc,char const *argv[]){
    Mat_Grph G;
    create_grph(&G);
    for (int i=0;i<G.vertex_num;i++){
        for (int j=0;j<G.vertex_num;j++){
            printf("%d ",G.arc[i][j]);
        }
        printf("\n");
    }
    dijkstra(&G);
    return 0;
}