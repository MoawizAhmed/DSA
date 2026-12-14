#include <iostream>
using namespace std;
// int max(int n, int arr[])
// {
//     int maximum = arr[0];
//     for (int i = 0; i < n; i++)
//     {
//         if (arr[i] > maximum)
//         {
//             maximum = arr[i];
//         }
//     }
//     return maximum;
// }
// void countingsort(int n, int arr[], int place)
// {
//     int count[10] = { 0 };
//     int* newarr = new int[n];

//     for (int i = 0; i < n; i++)
//     {
//         newarr[i] = 0;
//     }

//     for (int i = 0; i < n; i++)
//     {
//         int index = (arr[i] / place) % 10;
//         count[index]++;
//     }

//     for (int i = 1; i < 10; i++)
//     {
//         count[i] = count[i - 1] + count[i];
//     }

//     for (int i = n - 1; i >= 0; i--)
//     {
//         int index = (arr[i] / place) % 10;
//         newarr[--count[index]] = arr[i];
//     }

//     for (int i = 0; i < n; i++)
//     {
//         arr[i] = newarr[i];
//     }
//     delete newarr;
// }
// void radixsort(int n, int arr[])
// {
//     int maximum = max(n, arr);
//     int pos = 0;
//     while (maximum > 0)
//     {
//         maximum /= 10;
//         pos++;
//     }
//     int place = 1;
//     for (int i = 0; i < pos; i++)
//     {
//         countingsort(n, arr, place);
//         place *= 10;
//     }
// }
// int partition(int arr[], int l, int r)
// {
//     int pivot = arr[l];
//     int start = l + 1;
//     int end = r;

//     while (start < end)
//     {
//         while (start <= r && arr[start] <= pivot)
//         {
//             start++;
//         }
//         while (end > l && arr[end] > pivot)
//         {
//             end--;
//         }
//         if (start < end)
//         {
//             int temp = arr[start];
//             arr[start] = arr[end];
//             arr[end] = temp;
//         }
//     }

//     int temp = arr[end];
//     arr[l] = arr[end];
//     arr[end] = temp;

//     return end;
// }
// void quicksort(int arr[], int l, int r)
// {
//     if (l < r)
//     {
//         int loc = partition(arr, l, r);
//         quicksort(arr, l, loc - 1);
//         quicksort(arr, loc + 1, r);
//     }
// }
// void merge(int arr[], int l, int m, int r)
// {
//     int n1 = m - l + 1;
//     int n2 = r - m;

//     int* la = new int[n1];
//     int* ra = new int[n2];
//     for (int i = 0; i < n1; i++)
//     {
//         la[i] = arr[i + l];
//     }

//     for (int i = 0; i < n2; i++)
//     {
//         ra[i] = arr[i + m + 1];
//     }
//     int i = 0;int j = 0;int k = l;
//     while (i < n1 && j < n2)
//     {
//         if (la[i] < ra[j])
//         {
//             arr[k++] = la[i++];
//         }
//         else
//         {
//             arr[k++] = ra[j++];
//         }
//     }
//     while (i < n1)
//     {
//         arr[k++] = la[i++];
//     }
//     while (j < n2)
//     {
//         arr[k++] = ra[j++];
//     }
//     delete[] la;
//     delete[] ra;
// }

// void mergesort(int arr[], int l, int r)
// {
//     if (l < r)
//     {
//         int mid = l + (r - l) / 2;
//         mergesort(arr, l, mid);
//         mergesort(arr, mid + 1, r);
//         merge(arr, l, mid, r);
//     }

// }
// int main()
// {
//     int arr[6] = { 7,4,6,3,1,5 };
//     mergesort(arr, 0, 5);
//     for (int i = 0; i < 6; i++)
//     {
//         cout << arr[i] << " ";
//     }

//     return 0;
// }
enum state
{
    EMPTY,
    OCCUPIED,
    DELETED
};
class hashtable
{
private:
    string* arr;
    state* states;
    int size;
    int capacity;
public:
    hashtable()
    {
        this->capacity = 20;
        this->size = 0;
        arr = new string[capacity];
        states = new state[capacity];
        for (int i = 0; i < capacity; i++)
        {
            states[i] = EMPTY;
        }
    }
    int key(string word)
    {
        int s = 0;
        for (int i = 0; i < word.length(); i++)
        {
            s += word[i];
        }
        return s + 21;
    }
    int hash1(string word)
    {
        return key(word) % capacity;
    }
    int hash2(string word)
    {
        return 7 - key(word) % 7;
    }
    int probe(int i, string word)
    {
        return (hash1(word) + i * hash2(word)) % capacity;
    }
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
            else
            {
                n++;
            }
        }
    }
    bool insertinternal(string word)
    {
        int lastdeleted = -1;
        for (int i = 0; i < capacity; i++)
        {
            int probee = probe(i, word);
            if (states[probee] == DELETED)
            {
                lastdeleted = probee;
            }
            else if (states[probee] == OCCUPIED)
            {
                if (arr[probee] == word)
                {
                    cout << "Duplicate" << endl;
                    return false;
                }
            }
            else
            {
                if (lastdeleted != -1)
                {
                    probee = lastdeleted;
                }

                arr[probee] = word;
                states[probee] = OCCUPIED;
                size++;
                return true;

            }
        }
        return false;
    }
    void rehashing()
    {
        int oldcapacity = capacity;
        int newcapacity = nextprime(capacity * 2);
        this->capacity = newcapacity;
        string* oldarr = arr;
        state* oldstates = states;
        arr = new string[capacity];
        states = new state[capacity];
        size = 0;
        for (int i = 0; i < capacity; i++)
        {
            states[i] = EMPTY;
        }
        for (int i = 0; i < oldcapacity; i++)
        {
            if (oldstates[i] == OCCUPIED)
            {
                insertinternal(oldarr[i]);
            }
        }
        delete[] oldarr;
        delete[] oldstates;
    }
    int search(string word)
    {
        for (int i = 0; i < capacity; i++)
        {
            int probee = probe(i, word);
            if (states[probee] == EMPTY)
            {
                return -1;
            }

            if (states[probee] == OCCUPIED)
            {
                if (arr[probee] == word)
                {
                    return probee;
                }
            }
        }
        return -1;
    }
    double loadfactor()
    {
        return (double)size / capacity;
    }
    void insert(string word)
    {
        int index = search(word);
        if (index != -1)
        {
            cout << "Duplicate" << endl;
            return;
        }
        if (arr[index] == word)
        {
            cout << "Duplicate" << endl;
            return;
        }
        if (!insertinternal(word))
        {
            cout << "insertion failed" << endl;
            return;
        }
        if (loadfactor() > 0.7)
        {
            rehashing();
        }
    }
    void deleteword(string word)
    {
        int index = search(word);
        if (index == -1)
        {
            cout << "Word does not exists" << endl;
            return;
        }
        else
        {
            states[index] = DELETED;
            size--;
            return;
        }
    }
    void display()
    {
        for (int i = 0; i < capacity; i++)
        {
            if (states[i] == OCCUPIED)
            {
                cout << arr[i] << " " << endl;
            }

        }

    }
};
int getmax(string arr[], int n)
{
    int maximum = arr[0].length();
    for (int i = 0; i < n; i++)
    {
        if (arr[i].length() > maximum)
        {
            maximum = arr[i].length();
        }
    }
    return maximum;
}
void countingsort(string arr[], int n, int place)
{
    int count[10] = { 0 };
    string* newarr = new string[n];
    for (int i = 0; i < n; i++)
    {
        newarr[i] = "";
    }
    for (int i = 0; i < n; i++)
    {
        int index = (arr[i].length() / place) % 10;
        count[index]++;
    }
    for (int i = 1; i < 10; i++)
    {
        count[i] = count[i - 1] + count[i];
    }
    for (int i = n - 1; i >= 0; i--)
    {
        int index = (arr[i].length() / place) % 10;
        newarr[--count[index]] = arr[i];
    }
    for (int i = 0; i < n; i++)
    {
        arr[i] = newarr[i];
    }
    delete[] newarr;
}
void radixsort(string arr[], int n)
{
    int maximum = getmax(arr, n);
    int pos = 0;
    while (maximum > 0)
    {
        maximum /= 10;
        pos++;
    }
    int place = 1;
    for (int i = 0; i < pos; i++)
    {
        countingsort(arr, n, place);
        place *= 10;
    }
}
class minheaps
{
    int* arr;
    int size;
    int capacity;
public:
    minheaps(int capacity)
    {
        this->capacity = capacity;
        arr = new int[capacity];
        size = 0;
    }
    int getparent(int i) { return (i - 1) / 2; }
    int getrightchild(int i) { return i * 2 + 2; }
    int getleftchild(int i) { return i * 2 + 1; }
    void heapifyup(int i)
    {
        while (i > 0)
        {
            int parent = getparent(i);
            if (arr[parent] > arr[i])
            {
                int temp = arr[parent];
                arr[parent] = arr[i];
                arr[i] = temp;
                i = parent;
            }
            else
            {
                return;
            }
        }
    }
    void heapifydown(int i)
    {
        int l = getleftchild(i);
        int r = getrightchild(i);
        int smallest = i;
        while (true)
        {
            smallest = i;
            l = getleftchild(i);
            r = getrightchild(i);
            if (l < size && arr[l] < arr[smallest])
            {
                smallest = l;
            }
            if (r < size && arr[r] < arr[smallest])
            {
                smallest = r;
            }

            if (smallest != i)
            {
                int temp = arr[smallest];
                arr[smallest] = arr[i];
                arr[i] = temp;
                i = smallest;
            }
            else
            {
                return;
            }
        }
    }
    void insert(int value)
    {
        if (size == capacity)
        {
            cout << "heap is full" << endl;
            return;
        }
        arr[size++] = value;
        heapifyup(size - 1);
    }
    void remove()
    {
        if (size == 0)
        {
            cout << "heap is empty " << endl;
            return;
        }
        arr[0] = arr[size - 1];
        size--;
        heapifydown(0);
    }
    void buildheap(int arrp[], int n)
    {
        this->size = n;
        for (int i = 0; i < n; i++)
        {
            arr[i] = arrp[i];
        }
        for (int i = (n / 2) - 1; i >= 0; i--)
        {
            heapifydown(i);
        }
    }
    void heapsort()
    {
        int originalsize=size;
        for (int i = size - 1; i >= 0; i--)
        {
            int temp = arr[0];
            arr[0] = arr[i];
            arr[i] = temp;
            size--;
            heapifydown(0);
        }
        size=originalsize;
    }
    void display()
    {
        for (int i = 0; i < size; i++)
        {
            cout << arr[i] << " ";
        }
    }
};

int main()
{
    // string arr[10] = { "Kindness", "Politeness", "Understandable", "Empathy", "Knowledge",
    //  "Gratitude", "Patience", "Righteous", "Appreciate", "Easy" };

    // radixsort(arr, 10);
    // for (int i = 0; i < 10; i++)
    // {
    //     cout << arr[i] << " ";
    // }

    // hashtable h;
    // for (int i = 0; i < 10; i++)
    // {
    //     h.insert(arr[i]);
    // }
    // h.display();
    // if (h.search("Empathy") == -1)
    // {
    //     cout << "Does not exists";
    // }
    // else
    // {
    //     cout << "exists";
    // }
    minheaps h(7);
    h.insert(8);
    h.insert(9);
    h.insert(10);
    h.insert(1);
    h.insert(2);
    h.remove();
    h.display();
    return 0;
}