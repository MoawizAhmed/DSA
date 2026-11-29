//======= GRAPHS ===========
#include <iostream>
using namespace std;
// const int V=5;
// int arr[V][V];
// int q[V];
// bool visited[V]={false};
// int front = 0, rear = 0;

// class node
// {
//  public:
//  node* next;
//  int vertex;
//  node(int vertex)
//  {
//   next=nullptr;
//   this->vertex=vertex;
//  }
// };
// node* head[V];
// void addnode(int u,int vertex)
// {
//     node* n=new node(vertex);
//     if(head[u]==nullptr)
//     {
//         head[u]=n;
//         return;
//     }
//     n->next=head[u];
//     head[u]=n;
//     return;
// }
// void addedge(int u,int v)
// {
//  arr[u][v]=1;
//  arr[v][u]=1;
// }

// void BFS(int start)
// {
//   q[rear++]=start;
//   visited[start]=true;
//   while(front<rear)
//   {
//     int u=q[front++];
//    cout<<u<<" ";
   
//    for(int i=0 ; i<V ; i++)
//    {
//     if(arr[u][i]==1 && !visited[i])
//     {
//         visited[i];
//         q[rear++]=i;
//     }
//    }
//   }
// }
// void dfs(int u)
// {
//     visited[u]=true;
//     cout<<u<<" ";

//     for (int v = 0; v < V; v++)
//     {
//         if(arr[u][v]==1 && !visited[v])
//         {
//             dfs(v);
//         }
//     }
    
// }
bool visited[V];
bool hascycle(int u,int parent)
{
 visited[u]=true;

 for (int i = 0; i < V; i++)
 {
    if(arr[u][i]==1)
    {
     if(!visited[i])
     {
        if(hascycle(i,u))
        {
            return true;
        }
     }
     else if(i!=parent)
     {
      return true;
     }
    }
 }
 return false;
}
const int V=5;
int arr[V][V];
void addedgedijkstra(int u, int v, int w)
{
   arr[u][v]=w;
   arr[v][u]=w;
}
int mindist(int dist[],bool done[])
{
  int min=9999;
  int index=-1;
  for (int i = 0; i < V; i++)
  {
    if (!done[i] && dist[i]<min)
    {
        min=dist[i];
        index=i;
    }
  }
  return index;
}
void dijkstra(int src)
{
  int dist[V];
  bool done[V];

  for (int i = 0; i < V; i++)
  {
    dist[i]=9999;
    done[i]=false;
  }
  dist[src]=0;
  for (int i = 0; i < V-1; i++)
  {
    int u=mindist(dist,done);
    if (u==-1)
    {
        return;
    }
    done[u]=true;   
    for (int v = 0; v < V; v++)
    {
        if(!done[v]
        && arr[u][v]!=0
        && dist[u]+arr[u][v] < dist[v] )
        {
            dist[v]=dist[u]+arr[u][v];
        }
    }
  }
      cout << "Vertex  Distance from source\n";

    for (int i = 0; i < V; i++)
    {
        cout << i << "       ";

        if (dist[i] == 9999)
            cout << "Unreachable";
        else
            cout << dist[i];

        cout << endl;
    }

}
int main()
{
  addedgedijkstra(0,1,3);
  addedgedijkstra(0,2,2);
  addedgedijkstra(1,2,1);
  addedgedijkstra(2,5,4);
  addedgedijkstra(0,4,5);
  dijkstra(0);
}