#include <iostream>
using namespace std;
// class node
// {
// public:
//  node* next;
//  int value;
//  node(int value)
//  {
//     this->value=value;
//     next=nullptr;
//  }
// };

// class hashtable
// {
// public:
// node** heads;
// int size;
// hashtable(int size)
// {
//   this->size=size;
//   heads=new node*[size];

//   for (int i = 0; i < size; i++)
//   {
//     heads[i]=nullptr;
//   }
// }

// int hashfunction(int key)
// {
//  return key%size;
// }
// bool dupli(int key)
// {
//  int index=hashfunction(key);
//  node* current=heads[index];

//  while(current!=nullptr)
//  {
//     if(current->value==key)
//     {
//         return true;
//     }
//     current=current->next;
//  }
//  return false;
// }
// void insert(int key)
// {
//     if(dupli(key))
//     {
//         cout<<"Duplicate!"<<endl;
//         return;
//     }
//   int index=hashfunction(key);
//   node* newnode=new node(key);
//   newnode->next=heads[index];
//   heads[index]=newnode;
// }
// void remove(int key)
// {
//  int index=hashfunction(key);
//  node* current=heads[index];
//  node* parent=nullptr;
//  while(current!=nullptr)
//  {
//   if(current->value==key)
//   {
//     break;
//   }
//   parent=current;
//   current=current->next;
//  }
//   if(current == nullptr)
//     {
//         cout << "Key not found!" << endl;
//         return;
//     }
//  if(parent==nullptr)
//  {
//     heads[index]=current->next;
//     delete current;
//     return;
//  }
//  else
//  {
//     parent->next=current->next;
//     delete current;
//  }
// }
//};

enum state
{
    OCCUPIED,
    DELETED,
    EMPTY,
};
class openhashing
{
public:
    int size;
    int count;
    int mode;
    state* states;
    int* arr;
    openhashing() {}
    bool isprime(int n)
    {
        if (n < 2) return false;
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

    void initialize(int size, int m)
    {
        this->mode = m;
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
        count = 0;
        states = new state[size];
        arr = new int[size];
        for (int i = 0; i < size; i++)
        {
            states[i] = EMPTY;
        }
    }
    int hash1(int key)
    {
        return key % size;
    }
    int hash2(int key)
    {
        return 7 - (key % 7);
    }
    int probe(int key, int j)
    {
        if (mode == 1)
        {
            return (hash1(key) + j) % size;
        }
        else if (mode == 2)
        {
            return (hash1(key) + j * j) % size;
        }
        else
        {
            return (hash1(key) + hash2(key) * j) % size;
        }
    }
    bool insertInternal(int key)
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
                    return false;
                }
            }
            else if (states[hash] == DELETED)
            {
                if (firstdeleted == -1)
                {
                    firstdeleted = hash;
                }

            }
            else
            {
                if (firstdeleted != -1)
                {
                    hash = firstdeleted;
                }
                arr[hash] = key;
                states[hash] = OCCUPIED;
                count++;
                return true;
            }
        }
        if (firstdeleted != -1)
        {
            arr[firstdeleted] = key;
            states[firstdeleted] = OCCUPIED;
            count++;
            return true;
        }
        return false;
    }
    int search(int key) {

        for (int j = 0; j < size; j++) {

            int index = probe(key, j);

            if (states[index] == EMPTY) {
                return -1;
            }

            if (states[index] == OCCUPIED &&
                arr[index] == key) {

                return index;
            }
        }

        return -1;
    }
    double loadfactor()
    {
        return (double)count / size;
    }
    void insert(int key)
    {
        if (search(key) != -1)
        {
            cout << "Duplicate" << endl;
            return;
        }
        if (loadfactor() >= 0.7)
        {
            rehash();
        }
        if (!insertInternal(key)) {
            cout << "insertion failed" << endl;
            return;
        }
    }
    void remove(int key)
    {
        int index = search(key);
        if (index == -1) { cout << "not found"; return; }

        states[index] = DELETED;
        count--;
        return;
    }
    void rehash()
    {
        state* oldstates = states;
        int* oldarr = arr;
        int oldsize = size;
        this->size = nextprime(2 * oldsize);
        initialize(size, 1);

        for (int i = 0; i < oldsize; i++)
        {
            if (oldstates[i] == OCCUPIED)
            {
                insertInternal(oldarr[i]);
            }
        }
        delete[] oldarr;
        delete[] oldstates;
    }
};
int main()
{

}