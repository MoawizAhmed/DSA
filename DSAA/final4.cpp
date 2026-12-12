#include <iostream>
using namespace std;
// void addedge(int** arr, int u, int v, int w)
// {
//     arr[u][v] = w;
//     arr[v][u] = w;
// }
// int mindistance(int dist[], int V, bool visited[])
// {

//     int u = -1;
//     int min = 9999;
//     for (int i = 0; i < V; i++)
//     {
//         if (!visited[i] && dist[i] < min)
//         {
//             min = dist[i];
//             u = i;
//         }
//     }
//     return u;
// }
// void dijkstra(int** arr, int V, bool visited[], int src)
// {
//     int* dist = new int[V];
//     for (int i = 0; i < V; i++)
//     {
//         dist[i] = 9999;
//         visited[i] = false;
//     }
//     dist[src] = 0;
//     for (int count = 0;count < V;count++)
//     {
//         int u = mindistance(dist, V, visited);
//         if (u==-1)
//         {
//             return;
//         }

//         visited[u] = true;
//         for (int i = 0; i < V; i++)
//         {
//             if (arr[u][i] != 0 && !visited[i] && dist[u] + arr[u][i] < dist[i])
//             {
//                 dist[i] = dist[u] + arr[u][i];
//             }
//         }
//     }
//     for (int i = 0; i < V; i++)
//     {
//         cout << i << " " << dist[i] << endl;;
//     }
//     delete[] dist; 
// }
// int main()
// {
//     const int V = 5;
//     int** arr = new int* [V];
//     for (int i = 0; i < V; i++)
//     {
//         arr[i] = new int[V];
//     }
//     bool visited[V];

//     return 0;
// }
enum state
{
    OCCUPIED,
    DELETED,
    EMPTY,
};
bool isprime(int n)
{
    for (int i = n - 1; i > 1; i--)
    {
        if (n % i == 0)
        {
            return false;
        }
    }
    return true;
}
int nextprime(int n)
{
    while (true)
    {
        if (isprime(n))
        {
            return n;
        }
        n++;
    }
}
class hashing
{
    int* arr;
    int size;
    int count;
    state* states;
    hashing(int size)
    {
        if (size < 7)
        {
            this->size = 7;
        }
        else
        {
            if (isprime(size))
            {
                this->size = size;
            }
            else
            {
                int n = nextprime(size);
                this->size = n;
            }
        }
        arr = new int[size];
        states = new state[size];
        for (int i = 0; i < size; i++)
        {
            states[i] = EMPTY;
        }
        this->count = 0;
    }

    int hash1(int n)
    {
        return n % size;
    }
    int hash2(int n)
    {
        return 7 - (n % 7);
    }
    int probe(int n, int j)
    {
        return (hash1(n) + j * hash2(n)) % size;
    }

    void insertinternal(int key)
    {
        int firstdeleted = -1;
        for (int i = 0; i < size; i++)
        {
            int hash = probe(key, i);
            if (states[hash] == OCCUPIED)
            {
                if (arr[hash] == key)
                {
                    cout << "Duplicate" << endl;
                    return;
                }
            }
            else if (states[hash] == DELETED)
            {
                firstdeleted = hash;
            }
            else
            {
                if (firstdeleted != -1)
                {
                    hash = firstdeleted;
                }
                arr[hash] = key;
                count++;
                states[hash] = OCCUPIED;
                return;
            }
        }
    }
    int search(int key)
    {
        for (int i = 0; i < size; i++)
        {
            int hash = probe(key, i);
            if (states[hash] == EMPTY)
                return -1;
            if (arr[hash] == key && states[hash] != DELETED)
            {
                return hash;
            }
        }
        return -1;
    }
    void remove(int key)
    {
        int hash = search(key);
        if (hash == -1)
        {
            cout << "Key not found" << endl;
            return;
        }

        states[hash] = DELETED;
        count--;
    }
    void rehash()
    {
        int oldsize = size;
        int* oldarr = arr;
        state* oldstates = states;
        int newsize = nextprime(2 * oldsize);
        this->size = newsize;
        arr = new int[size];
        states = new state[size];
        for (int i = 0; i < size; i++)
        {
            states[i] = EMPTY;
        }
        count = 0;
        for (int i = 0; i < oldsize; i++)
        {
            if (oldstates[i] == OCCUPIED)
            {
                insert(oldarr[i]);
            }
        }
        delete[] oldarr;
        delete[] oldstates;
    }
    double loadfactor() { return (double)count / size; }
    void insert(int key)
    {
        if (search(key) != 0)
        {
            cout << "The key already exists!" << endl;
            return;
        }
        if (loadfactor() >= 0.7)
        {
            rehash();
        }

        insertinternal(key);

    }
};