#include <iostream>
#include <queue>
using namespace std;
class node
{
public:
    int vertex;
    node* next;
    node(int vertex)
    {
        this->vertex = vertex;
        next = nullptr;
    }
};
// void addedge(int** arr, int u, int v)
// {
//     arr[u][v] = 1;
//     arr[v][u] = 1;
// }
// node** adgecencylist(int** arr, int n)
// {
//     node** result = new node * [n];
//     for (int i = 0; i < n; i++)
//     {
//         result[i] = nullptr;
//     }
//     for (int i = 0; i < n; i++)
//     {
//         for (int j = 0; j < n; j++)
//         {
//             if (arr[i][j] == 1)
//             {
//                 node* newnode = new node(j);
//                 if (result[i] == nullptr)
//                 {
//                     result[i] = newnode;
//                 }
//                 else
//                 {
//                     newnode->next = result[i];
//                     result[i] = newnode;
//                 }
//             }
//         }
//     }
//     return result;
// }
// void bfs(int** arr, int n, int start, int end, bool visited[],int &count,bool reached)
// {
//     queue<int> q;
//     q.push(start);
//     visited[start] = true;
//     reached=false;
//     while (!q.empty())
//     {
//         int u = q.front();
//         q.pop();
//         if (u==end)
//         {
//             cout<<"Destination reached"<<endl;
//             reached=true;
//             return;
//         }

//         for (int i = 0; i < n; i++)
//         {
//             if (arr[u][i]==1 && visited[i]!=true)
//             {
//             q.push(i);
//             count++;
//             visited[i]=true;
//             }
//         }
//       if (reached==false)
//       {
//         cout<<"Hospital is unreachable!"<<endl;
//       }
//     }
// }
void addedgedirected(int** arr, int u, int v)
{
    arr[u][v] = 1;
}
bool hascycle(int** arr, bool visited[], int start, int n, int parent)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[start][i] == 1)
        {
            if (!visited[i])
            {
                if (hascycle(arr, visited, i, n, start))
                {
                    return true;
                }
            }
            else if (parent != i)
            {
                for (int i = start; i < n; i++)
                {
                    //Displays the modules involved in any one detected cycle.
                    if (visited[i])
                    {
                        cout << i << " ";
                    }
                }
                cout << "Deployment not possible" << endl;
                return true;
            }
        }
    }
    cout << "Deployement possible" << endl;
    return false;
}
int main()
{
    //     int numberoflocations;
    //     int roads;
    //     cout << "Enter the number of locations:" << endl;
    //     cin >> numberoflocations;
    //     cout << "Enter the number of roads" << endl;
    //     cin >> roads;
    //     int** arr = new int* [numberoflocations];
    //     for (int i = 0; i < numberoflocations; i++)
    //     {
    //         arr[i] = new int[numberoflocations];
    //     }
    //     int startingloc;
    //     int destination;
    //     cout << "Enter the starting location:" << endl;
    //     cin >> startingloc;
    //     cout << "Enter the destination hospital:" << endl;
    //     cin >> destination;
    //    int count=0;
    int smodules;
    int dependecy;
    cout << "Enter the number of software modules" << endl;
    cin >> smodules;
    cout << "Enter the number of dependency relationships" << endl;
    cin >> dependecy;
    bool* visited = new bool[smodules];
    for (int i = 0; i < smodules; i++)
    {
        visited[i] = false;
    }

    return 0;
}