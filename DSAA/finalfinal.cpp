#include <iostream>
using namespace std;
//AVL
class treenode
{
private:
    int vertex;
    treenode* left;
    treenode* right;
    int height;
    treenode(int vertex)
    {
        this->vertex = vertex;
        left = nullptr;
        right = nullptr;
        height = 0;
    }
    int getheight(treenode* h)
    {
        if (h == nullptr)
        {
            return -1;
        }
        return h->height;
    }
    int balancefactor(treenode* root)
    {
        return  getheight(root->left) - getheight(root->right);
    }
    int max(int l, int r)
    {
        if (l > r)
        {
            return l;
        }
        else
        {
            return r;
        }
    }
    void updateheight(treenode* root)
    {
        root->height = 1 + max(getheight(root->left), getheight(root->right));
    }
    treenode* rightrotation(treenode* y)
    {
        treenode* x = y->left;
        treenode* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateheight(y);
        updateheight(x);
        return x;
    }
    treenode* leftrotation(treenode* x)
    {
        treenode* y = x->right;
        treenode* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateheight(x);
        updateheight(y);
        return y;
    }
    treenode* findmin(treenode* root)
    {
        while (root->left != nullptr)
        {
            root = root->left;
        }
        return root;
    }
public:
    treenode* insert(int value, treenode* root)
    {
        if (root == nullptr)
        {
            return new treenode(value);
        }
        else if (value < root->vertex)
        {
            root->left = insert(value, root->left);
        }
        else if (value > root->vertex)
        {
            root->right = insert(value, root->right);
        }
        else
        {
            return root;
        }
        if (root == nullptr)
        {
            return root;
        }
        updateheight(root);
        int balance = balancefactor(root);
        //ll
        if (balance > 1 && value < root->left->vertex)
        {
            return rightrotation(root);
        }

        //lr
        if (balance > 1 && value > root->left->vertex)
        {
            root->left = leftrotation(root->left);
            return rightrotation(root);
        }
        //rr
        if (balance < -1 && value > root->right->vertex)
        {
            return leftrotation(root);
        }

        //rl
        if (balance < -1 && value < root->right->vertex)
        {
            root->right = rightrotation(root->right);
            return leftrotation(root);
        }
        return root;
    }
    treenode* remove(int value, treenode* root)
    {
        if (root == nullptr)
        {
            return root;
        }
        else if (value < root->vertex)
        {
            root->left = remove(value, root->left);
        }
        else if (value > root->vertex)
        {
            root->right = remove(value, root->right);
        }
        else
        {
            treenode* temp;
            if (root->left == nullptr || root->right == nullptr)
            {
                temp = root->left ? root->left : root->right;
                delete root;
                return temp;
            }
            temp = findmin(root->right);
            root->vertex = temp->vertex;
            root->right = remove(temp->vertex, root->right);
        }
        updateheight(root);
        int balance = balancefactor(root);

        //ll
        if (balance > 1 && balancefactor(root->left) >= 0)
        {
            return rightrotation(root);
        }

        //lr
        if (balance > 1 && balancefactor(root->left) < 0)
        {
            root->left = leftrotation(root->left);
            return rightrotation(root);
        }

        //rr
        if (balance < -1 && balancefactor(root->right) <= 0)
        {
            return leftrotation(root);
        }

        //rl
        if (balance < -1 && balancefactor(root->right) > 0)
        {
            root->right = rightrotation(root->right);
            return leftrotation(root);
        }
        return root;
    }
};

int mindist(bool done[], int dist[], int V)
{
    int u = -1;
    int minimum = 9999;
    for (int i = 0; i < V; i++)
    {
        if (!done[i] && dist[i] < minimum)
        {
            minimum = dist[i];
            u = i;
        }
    }
    return u;
}
void dijkstra(int** arr, int V, int src)
{
    int* dist = new int[V];
    bool* done = new bool[V];
    for (int i = 0; i < V; i++)
    {
        dist[i] = 9999;
        done[i] = false;
    }
    dist[src] = 0;

    for (int i = 0; i < V - 1; i++)
    {
        int u = mindist(done, dist, V);
        if (u == -1)
        {
            return;
        }
        done[u] = true;
        for (int i = 0; i < V; i++)
        {
            if (arr[u][i] != 0 && !done[i] && dist[u] + arr[u][i] < dist[i])
            {
                dist[i] = dist[u] + arr[u][i];
            }
        }
    }
}
void prim(int** arr, int V)
{
    bool* visited = new bool[V];
    int* parent = new int[V];
    int* dist = new int[V];
    for (int i = 0; i < V; i++)
    {
        visited[i] = false;
        parent[i] = -1;
        dist[i] = 9999;
    }

    dist[0] = 0;
    for (int i = 0; i < V - 1; i++)
    {
        int u = mindist(visited, dist, V);
        if (u == -1)
        {
            break;
        }
        visited[u] = true;
        for (int i = 0; i < V; i++)
        {
            if (arr[u][i] != 0 && !visited[i] && arr[u][i] < dist[i])
            {
                dist[i] = arr[u][i];
                parent[i] = u;
            }
        }
    }
}
void bfs(int** arr, int V, int start, bool* visited)
{
    int* queue = new int[V];
    int rear = 0;int front = 0;
    queue[rear++] = start;
    visited[start] = true;
    while (rear != front)
    {
        int u = queue[front++];
        cout << u << " ";
        for (int i = 0; i < V; i++)
        {
            if (arr[u][i] == 1 && !visited[i])
            {
                visited[i] = true;
                queue[rear++] = i;
            }
        }
    }
}
void dfs(int** arr, bool* visited, int start, int V)
{
    visited[start] = true;
    cout << start << " ";
    for (int i = 0; i < V; i++)
    {
        if (!visited[i] && arr[start][i])
        {
            dfs(arr, visited, i, V);
        }
    }
}
bool hascycle(int** arr, int V, int u, int parent, bool* visited)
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
class edge
{
public:
    int u;
    int v;
    int w;
    edge(int u, int v, int w)
    {
        this->u = u;
        this->v = v;
        this->w = w;

    }
};
int findset(int x, int parent[])
{
    while (parent[x] != x)
    {
        x = parent[x];
    }
    return x;
}
void sortedges(edge* arr, int E)
{
    for (int i = 0; i < E - 1; i++)
    {
        for (int j = 0; j < E - 1 - i; j++)
        {
            if (arr[j].w > arr[j + 1].w)
            {
                edge temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
void kruskal(edge arr[], int V, int E)
{
    int count = 0;
    int total = 0;
    int* parent = new int[V];
    for (int i = 0; i < V; i++)
    {
        parent[i] = i;
    }
    sortedges(arr, E);
    for (int i = 0; i < E && count < V - 1; i++)
    {
        int a = findset(arr[i].u, parent);
        int b = findset(arr[i].v, parent);
        if (a != b)
        {
            count++;
            total += arr[i].w;
            parent[a] = b;
        }
    }
}
class maxheap
{
    int* arr;
    int size;
    int capacity;

    int getparent(int i) { return (i - 1) / 2; }
    int getrightchild(int i) { return i * 2 + 2; }
    int getleftchild(int i) { return i * 2 + 1; }

    void heapifyup(int index)
    {
        while (index > 0)
        {
            int parent = getparent(index);
            if (arr[parent] < arr[index])
            {
                int temp = arr[parent];
                arr[parent] = arr[index];
                arr[index] = temp;
                index = parent;
            }
            else
            {
                break;
            }
        }
    }
    void heapifydown(int index)
    {
        int largest = index;
        while (true)
        {
            largest = index;
            int l = getleftchild(largest);
            int r = getrightchild(largest);

            if (r<size && arr[r] > arr[largest])
            {
                largest = r;
            }
            if (l<size && arr[l] > arr[largest])
            {
                largest = l;
            }
            if (largest != index)
            {
                int temp = arr[largest];
                arr[largest] = arr[index];
                arr[index] = temp;
                index = largest;
            }
            else
            {
                break;
            }
        }
    }
public:
    maxheap(int capacity)
    {
        this->capacity = capacity;
        this->size = 0;
        arr = new int[capacity];
    }
    void insert(int value)
    {
        if (size == capacity)
        {
            return;
        }
        arr[size++] = value;
        heapifyup(size - 1);
    }
    void remove()
    {
        if (size == 0)
        {
            return;
        }

        arr[0] = arr[size - 1];
        size--;
        heapifydown(0);
    }
    void buildheap(int arrp[], int n)
    {
        if (n > capacity)
        {
            return;
        }

        this->capacity = n;
        this->size = n;
        for (int i = 0; i < size; i++)
        {
            arr[i] = arrp[i];
        }

        for (int i = (n / 2) - 1; i >= 0; i--)
        {
            heapifydown(i);
        }

    }
    void heapsort(int arrp[], int n)
    {
        buildheap(arrp, n);
        int originalsize = size;
        for (int i = n - 1; i > 0; i--)
        {
            int temp = arr[0];
            arr[0] = arr[i];
            arr[i] = temp;
            size--;
            heapifydown(0);
        }
        size = originalsize;
    }
};
class node
{
public:
    int value;
    node* next;
    node(int value) { this->value = value; next = nullptr; }
    node() { next = nullptr; }
};
class separatechaining
{
    int size;
    int capacity;
    node** list;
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
        while (!isprime(n))
        {
            n++;
        }
        return n;
    }
    separatechaining(int capacity)
    {
        if (!isprime(capacity))
        {
            this->capacity = nextprime(capacity);
        }
        else
        {
            this->capacity = capacity;
        }

        list = new node * [capacity];
        size = 0;
        for (int i = 0; i < capacity; i++)
        {
            list[i] = nullptr;
        }
    }

    int hashfun(int key)
    {
        return key % capacity;
    }
    double loadfactor()
    {
        return (double)size / capacity;
    }

    bool insertinternal(int value)
    {
        int hash = hashfun(value);
        node* newnode = new node(value);
        node* temp = list[hash];
        while (temp != nullptr)
        {
            if (temp->value == value)
            {
                cout << "Dupliate" << endl;
                return false;
            }
            temp = temp->next;
        }
        size++;
        newnode->next = list[hash];
        list[hash] = newnode;
        return true;
    }
    void rehash()
    {
        int oldsize = size;
        int oldcapacity = capacity;
        this->capacity = nextprime(capacity * 2);

        node** oldlist = list;
        list = new node * [capacity];
        for (int i = 0; i < capacity; i++)
        {
            list[i] = nullptr;
        }

        for (int i = 0; i < oldcapacity; i++)
        {
            node* temp = oldlist[i];
            while (temp != nullptr)
            {
                insertinternal(temp->value);
                temp = temp->next;
            }
        }
        delete[] oldlist;
    }
public:
    void insert(int value)
    {
        if (loadfactor() > 0.7)
        {
            rehash();
        }

        if (!insertinternal(value))
        {
            cout << "Insertion failed" << endl;
        }
    }
    void remove(int value)
    {
        int hash = hashfun(value);
        node* temp = list[hash];
        node* parent = list[hash];
        while (temp->value != value)
        {
            parent = temp;
            temp = temp->next;
        }

        parent->next = temp->next;
        delete temp;
        size--;
    }
};
bool issafe(int** arr, int x, int y, int r, int c)
{
    int i;int j;
    i = x - 1;
    while (i >= 0)
    {
        if (arr[i][y] == 1)
        {
            return false;
        }
        i--;
    }
    i = x - 1;
    j = y - 1;
    while (j >= 0 && i >= 0)
    {
        if (arr[i][j] == 1)
        {
            return false;
        }
        i--;
        j--;
    }
    i = x - 1;
    j = y + 1;
    while (i >= 0 && j < c)
    {
        if (arr[i][j] == 1)
        {
            return false;
        }
        i--;
        j++;
    }
    return true;
}
void queen(int** arr, int r, int c, int x, int y)
{
    if (x == r)
    {
        for (int i = 0; i < r; i++)
        {
            for (int j = 0; j < c; j++)
            {
                cout << arr[i][j] << " ";
            }
            cout << endl;
        }
        return;
    }

    for (int i = 0; i < c; i++)
    {
        if (issafe(arr, x, i, r, c))
        {
            arr[x][i] = 1;
            queen(arr, r, c, x + 1, i);
            arr[x][i] = 0;
        }
    }
}
node* merge(node* left, node* right) {
    node dummy(0);
    node* temp = &dummy;

    while (left != NULL && right != NULL) {
        if (left->value < right->value) {
            temp->next = left;
            left = left->next;
        }
        else {
            temp->next = right;
            right = right->next;
        }

        temp = temp->next;
    }

    if (left != NULL)
        temp->next = left;

    if (right != NULL)
        temp->next = right;

    return dummy.next;
}

node* mergesort(node* start) {
    if (start == NULL || start->next == NULL)
        return start;

    node* slow = start;
    node* fast = start->next;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    node* right = slow->next;
    slow->next = NULL;

    node* left = mergesort(start);
    right = mergesort(right);

    return merge(left, right);
}
int main()
{

    return 0;
}
