#include <iostream>
using namespace std;
class minheap
{
private:
    int size;
    int capacity;
    int* arr;
public:
    minheap(int c)
    {
        this->capacity = c;
        size = 0;
        arr = new int[capacity];
    }
    int getparent(int i) { return (i - 1) / 2; } int getrightchild(int i) { return i * 2 + 2; } int getleftchild(int i) { return i * 2 + 1; }
    void swap(int& a, int& b)
    {
        int temp = a;
        a = b;
        b = temp;
    }
    void heapifyup(int index)
    {
        while (index > 0)
        {
            int parent = getparent(index);
            if (parent > arr[index])
            {
                swap(arr[parent], arr[index]);
                index = parent;
                parent = getparent(index);
            }
            else
            {
                return;
            }
        }
    }
    void heapifydown(int index)
    {
        int smallest = index;
        while (true)
        {
            int right = getrightchild(index);
            int left = getleftchild(index);
            if (left < size && arr[left] < arr[smallest])
            {
                smallest = left;
            }
            if (right < size && arr[right] < arr[smallest])
            {
                smallest = right;
            }
            if (smallest != index)
            {
                swap(arr[smallest], arr[index]);
                index = smallest;
            }
            else
            {
                return;
            }
        }
    }
    void insert(int key)
    {
        if (size == capacity)
        {
            return;
        }
        arr[size++] = key;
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
};

// class maxheap
// {
//     int size;
//     int capacity;
//     int* arr;
// public:
//     maxheap(int capacity)
//     {
//         this->capacity = capacity;
//         arr = new int[capacity];
//         size = 0;
//     }
//     int getparent(int i) { return i -1 / 2; }
//     int getrightchild(int i) { return i * 2 + 2; }
//     int getleftchild(int i) { return i * 2 + 1; }
//     void swap(int& a, int& b)
//     {
//         int temp = a;
//         a = b;
//         b = temp;
//     }
//     void heapifyup(int index)
//     {

//         while (index > 0)
//         {
//             int parent = getparent(index);
//             if (arr[parent] < arr[index])
//             {
//                 swap(arr[parent], arr[index]);
//                 index = parent;
//             }
//             else
//             {
//                 break;
//             }
//         }
//     }
//     void heapifydown(int index)
//     {
//         int largest = index;
//         while (true)
//         {
//             int leftchild = getleftchild(index);
//         int rightchild = getrightchild(index);
//             if (leftchild<size && arr[leftchild]>arr[largest])
//             {
//                 largest = leftchild;
//             }
//             if (rightchild<size && arr[rightchild]>arr[largest])
//             {
//                 largest = rightchild;
//             }
//             if (largest != index)
//             {
//                 swap(arr[largest], arr[index]);
//                 index = largest;
//             }
//             else
//             {
//                 break;
//             }
//         }
//     }
//     void insert(int value)
//     {
//         if (size == capacity) { cout << "heap is full" << endl; }
//         arr[size] = value;
//         size++;
//         heapifyup(size - 1);
//     }
//     void deletemax()
//     {
//         if(size == 0)
//     {
//         cout << "Heap is empty" << endl;
//         return;
//     }
//         arr[0] = arr[size - 1];
//         size--;
//         if (size > 0)
//         {
//             heapifydown(0);
//         }
//     }
//  void buildheap(int arrp[], int c)
// {
//     if(c > capacity)
//     {
//         cout << "Capacity exceeded" << endl;
//         return;
//     }

//     size = c;

//     for(int i = 0; i < c; i++)
//     {
//         arr[i] = arrp[i];
//     }

//     for(int i = size/2 - 1; i >= 0; i--)
//     {
//         heapifydown(i);
//     }
// }
// };


// int main()
// {

//     return 0;
// }