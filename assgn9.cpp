#include <iostream>
using namespace std;

int q[50], f=0, r=-1, vis[50];
int parent[50];

void bfs(int a[10][10], int n, int s){
    for(int i=0;i<n;i++) vis[i]=0;
    f=0; r=-1;
    q[++r]=s;
    vis[s]=1;
    while(f<=r){
        int x=q[f++];
        cout<<x<<" ";
        for(int i=0;i<n;i++){
            if(a[x][i]==1 && vis[i]==0){
                vis[i]=1;
                q[++r]=i;
            }
        }
    }
}

void dfsRec(int a[10][10], int n, int s){
    vis[s]=1;
    cout<<s<<" ";
    for(int i=0;i<n;i++){
        if(a[s][i]==1 && vis[i]==0){
            dfsRec(a,n,i);
        }
    }
}

void dfs(int a[10][10], int n, int s){
    for(int i=0;i<n;i++) vis[i]=0;
    dfsRec(a,n,s);
}

int findp(int x){
    if(parent[x]==x) return x;
    return parent[x]=findp(parent[x]);
}

void unionp(int a, int b){
    a=findp(a);
    b=findp(b);
    parent[a]=b;
}

void kruskal(int edges[20][3], int m, int n){
    for(int i=0;i<n;i++) parent[i]=i;
    int c=0;
    for(int i=0;i<m;i++){
        int u=edges[i][0];
        int v=edges[i][1];
        int w=edges[i][2];
        int pu=findp(u);
        int pv=findp(v);
        if(pu!=pv){
            cout<<u<<" "<<v<<" "<<w<<endl;
            unionp(pu,pv);
            c++;
            if(c==n-1) break;
        }
    }
}

void prim(int a[10][10], int n){
    int sel[10];
    for(int i=0;i<n;i++) sel[i]=0;
    sel[0]=1;

    for(int e=0;e<n-1;e++){
        int x=-1, y=-1, w=9999;
        for(int i=0;i<n;i++){
            if(sel[i]==1){
                for(int j=0;j<n;j++){
                    if(sel[j]==0 && a[i][j]!=0 && a[i][j]<w){
                        w=a[i][j];
                        x=i; y=j;
                    }
                }
            }
        }
        sel[y]=1;
        cout<<x<<" "<<y<<" "<<w<<endl;
    }
}

void dijkstra(int a[10][10], int n, int s){
    int dist[10], used[10];
    for(int i=0;i<n;i++){
        dist[i]=9999;
        used[i]=0;
    }
    dist[s]=0;

    for(int k=0;k<n;k++){
        int u=-1, mn=9999;
        for(int i=0;i<n;i++){
            if(!used[i] && dist[i]<mn){
                mn=dist[i];
                u=i;
            }
        }
        used[u]=1;

        for(int v=0;v<n;v++){
            if(a[u][v]!=0){
                if(dist[u]+a[u][v] < dist[v]){
                    dist[v]=dist[u]+a[u][v];
                }
            }
        }
    }

    for(int i=0;i<n;i++){
        cout<<"dist["<<i<<"]="<<dist[i]<<endl;
    }
}

int main(){
    int n=5;

    int g[10][10]={
        {0,1,1,0,0},
        {1,0,1,1,0},
        {1,1,0,0,1},
        {0,1,0,0,1},
        {0,0,1,1,0}
    };

    cout<<"BFS: ";
    bfs(g,n,0);
    cout<<endl;

    cout<<"DFS: ";
    dfs(g,n,0);
    cout<<endl;

    int wgraph[10][10]={
        {0,2,3,0,0},
        {2,0,1,4,0},
        {3,1,0,0,5},
        {0,4,0,0,7},
        {0,0,5,7,0}
    };

    cout<<"Prim MST:"<<endl;
    prim(wgraph,n);

    int edges[20][3]={
        {0,1,2},
        {0,2,3},
        {1,2,1},
        {1,3,4},
        {2,4,5},
        {3,4,7}
    };

    cout<<"Kruskal MST:"<<endl;
    kruskal(edges,6,n);

    cout<<"Dijkstra:"<<endl;
    dijkstra(wgraph,n,0);

    return 0;
}
