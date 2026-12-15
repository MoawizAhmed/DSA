#include <iostream>
using namespace std;
void addedge(int arr[][5], int u, int v)
{
    arr[u][v] = 1;
    arr[v][u] = 1;
}
void addedgeW(int arr[][5], int u, int v, int w)
{
    arr[u][v] = w;
    arr[v][u] = w;
}
class node
{
public:
    char vertex;
    node* next;
    node(char vertex)
    {
        this->vertex = vertex;
        next = nullptr;
    }
    node()
    {
        vertex = '\0';
        next = nullptr;
    }
};
void insert(node** list, char u, char v)
{
    for (int i = 0; i < 5; i++)
    {
        if (list[i]->vertex == u)
        {
            node* newnode = new node(v);
            node* temp = list[i];
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = newnode;
            break;
        }
    }
    for (int i = 0; i < 5; i++)
    {
        if (list[i]->vertex == v)
        {
            node* newnode = new node(u);
            node* temp = list[i];
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = newnode;
            return;
        }
    }
}
void bfs(int V, int arr[][5])
{
    bool visited[5] = { false };
    int queue[5];
    int front = 0;int rear = 0;
    queue[rear++] = 0;
    visited[0] = true;
    while (rear != front)
    {
        int u = queue[front];
        front++;
        cout << u << " ";
        for (int v = 0; v < V; v++)
        {
            if (arr[u][v] == 1 && !visited[v])
            {
                queue[rear++] = v;
                visited[v] = true;
            }
        }
    }
}
void dfs(int V, bool visited[], int arr[][5], int u)
{

    for (int i = 0; i < V; i++)
    {
        if (arr[u][i] == 1 && !visited[i])
        {
            visited[i] = true;
            cout << i << " ";
            dfs(V, visited, arr, i);
        }
    }
}
bool hascycle(int arr[][5], int V, int u, int parent, bool visited[])
{
    visited[u] = true;
    for (int i = 0; i < V; i++)
    {
        if (arr[u][i] == 1)
        {
            if (!visited[i])
            {
                if (hascycle(arr, V, i, u, visited))
                {
                    return true;
                }
            }
            else if (i != parent)
            {
                return true;
            }
        }
    }
    return false;
}
void addedgedirected(int arr[][6], int u, int v)
{
    arr[u][v] = 1;
}
void calculateindegreearray(int arr[], int n, int org[][6])
{
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (org[i][j] == 1)
            {
                arr[j]++;
            }
        }
    }
}
void topologicalsort(int indegrees[], int arr[][6], int n)
{
    int queue[6];
    int rear = 0;int front = 0;
    for (int i = 0; i < n; i++)
    {
        if (indegrees[i] == 0)
        {
            queue[rear++] = i;
        }
    }
    int count = 0;
    while (rear != front)
    {
        int u = queue[front];
        front++;
        cout << u << " ";
        count++;
        for (int i = 0; i < n; i++)
        {
            if (arr[u][i] == 1)
            {
                indegrees[i]--;
                if (indegrees[i] == 0)
                {
                    queue[rear++] = i;
                }
            }
        }
    }
    if (count != n)
    {
        cout << "Cycle exists" << endl;
        return;
    }
}
int mindist(int dist[], bool visited[], int n)
{
    int u = -1;
    int min = 9999;
    for (int i = 0; i < n; i++)
    {
        if (!visited[i] && dist[i] < min)
        {
            min = dist[i];
            u = i;
        }
    }
    return u;
}
void dijkstra(int** arr, int V, int src)
{
    bool* visited = new bool[V];
    int* dist = new int[V];
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
        dist[i] = 9999;
    }
    dist[src] = 0;
    for (int i = 0; i < V - 1; i++)
    {
        int u = mindist(dist, visited, V);
        if (u == -1)
        {
            return;
        }
        visited[u] = true;
        for (int v = 0; v < V; v++)
        {
            if (arr[u][v] != 0 && !visited[v] && dist[u] + arr[u][v] < dist[v])
            {
                dist[v] = dist[u] + arr[u][v];
            }
        }
    }
    cout << "Output" << endl;
    for (int i = 0; i < V; i++)
    {
        cout << "Distance from " << src << "to " << i << "is " << dist[i] << endl;
    }
    delete[] visited;
    delete[] dist;

    return;
}
void prims(int** arr, int V)
{
    bool* visited = new bool[V];
    int* dist = new int[V];
    int* parent = new int[V];
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
        dist[i] = 9999;
        parent[i] = -1;
    }
    dist[0] = 0;
    for (int i = 0; i < V - 1; i++)
    {
        int u = mindist(dist, visited, V);
        if (u == -1)
        {
            return;
        }
        visited[u] = true;
        for (int v = 0; v < V; v++)
        {
            if (arr[u][v] != 0 && !visited[v] && arr[u][v] < dist[v])
            {
                dist[v] = arr[u][v];
                parent[v] = u;
            }
        }
    }
    delete[] visited;
    delete[] dist;
    delete[] parent;
}
class edge
{
public:
    int v;
    int u;
    int w;
    edge(int u, int v, int w)
    {
        this->u = u;
        this->v = v;
        this->w = w;
    }
};
void sortedges(edge arr[], int E)
{
    for (int i = 0; i < E - 1; i++)
    {
        for (int j = 0; j < E - 1 - i; j++)
        {
            if (arr[j].w > arr[j + 1].w)
            {
                edge temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }

        }

    }
}
int findset(int parent[], int x)
{
    while (parent[x] != x)
    {
        x = parent[x];
    }
    return x;
}
void kruskal(edge arr[], int V, int E)
{
    int* parent = new int[V];
    for (int i = 0; i < V; i++)
    {
        parent[i] = i;
    }
    sortedges(arr, E);
    int count = 0;
    int total = 0;
    for (int i = 0; i < E && count < V - 1; i++)
    {
        int a = findset(parent, arr[i].u);
        int b = findset(parent, arr[i].v);

        if (a != b)
        {
            total += arr[i].w;
            count++;
            parent[a] = b;
        }
    }
}
int main()
{
    // //adjacency matrix
    // const int V = 5;
    // int arr[V][V];
    // for (int i = 0; i < V; i++)
    // {
    //     for (int j = 0; j < V; j++)
    //     {
    //         arr[i][j] = 0;
    //     }
    // }
    // //adjacency list
    // node** list = new node * [V];
    // char arrp[V] = { 'a','b','c','d','e' };
    // for (int i = 0; i < V; i++)
    // {
    //     list[i] = new node(arrp[i]);
    // }
    // int arr[6][6];
    // addedgedirected(arr, 5, 0);
    // addedgedirected(arr, 5, 2);
    // addedgedirected(arr, 4, 0);
    // addedgedirected(arr, 4, 1);
    // addedgedirected(arr, 3, 1);
    // addedgedirected(arr, 2, 3);
    // int indegrees[6];
    // for (int i = 0; i < 6; i++)
    // {
    //     indegrees[i] = 0;
    // }
    // calculateindegreearray(indegrees, 6, arr);

    const int V = 5;
    int** arr = new int* [V];
    for (int i = 0; i < V; i++)
    {
        arr[i] = new int[V];
    }


}