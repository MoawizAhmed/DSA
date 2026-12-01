#include <iostream>
using namespace std;

// int partition(int arr[],int l,int u)
// {
// int pivot=arr[u];
// int start=l;
// int end=u-1;

//   while (start<=end)
//   {
//     while (start<=end && arr[start]<=pivot)
//     {
//         start++;
//     }
//     while (start<=end && arr[end]>pivot)
//     {
//         end--;
//     }
//     if (start<end)
//     {
//         int temp=arr[start];
//         arr[start]=arr[end];
//         arr[end]=temp;
//     }
//   }
//   int temp=arr[u];
//   arr[u]=arr[start];
//   arr[start]=temp;

// return start;
// }
// void quicksort(int arr[],int l,int u)
// {
//     if (l<u)
//     {
//    int loc=partition(arr,l,u);
//    quicksort(arr,l,loc-1);
//    quicksort(arr,loc+1,u);
//     }
// }
// class passenger
// {public:
//   string name;
//   int id;
//   int departuretime;// minutes away from flight
//   int ticketclass;
//   passenger(string name,int id,int d,int t)
//   {
//     this->name=name;
//     this->id=id;
//     departuretime=d;
//     ticketclass=t;
//   }
//   passenger(){}
// };
// void merge(passenger arr[],int l,int m,int r)
// {
//   int n1=m-l+1;
//   int n2=r-m;

//   passenger *la=new passenger[n1];
//   passenger *ra=new passenger[n2];
// int i=0;int j=0;

//    for (int i = 0; i < n1; i++)
//    {
//     la[i]=arr[i+l];
//    }
//    for (int i = 0; i < n2; i++)
//    {
//     ra[i]=arr[i+1+m];
//    }
//    i=0;j=0;int k=l;

//    while (i<n1 && j<n2)
//    {
//     if (la[i].departuretime <= ra[j].departuretime)
//     {
//         if (la[i].departuretime == ra[j].departuretime)
//         {
//          if (la[i].ticketclass<=ra[j].ticketclass)
//          {
//             arr[k++]=la[i++];
//          }
//          else
//          {
//          arr[k++]=ra[j++];
//          }
//         }
//         else
//         {
//             arr[k++]=la[i++];
//         }   
//     }
//     else if(la[i].departuretime > ra[j].departuretime)
//     {
//         arr[k++]=ra[j++];
//     }
//    }
//    while (i<n1)
//    {
//     arr[k++]=la[i++];
//    }
//    while (j<n2)
//    {
//     arr[k++]=ra[j++];
//    }
//    delete[] la;
//    delete[] ra;
// }

// void mergesort(passenger arr[],int l,int r)
// {
//     if(l<r)
//     {
// int mid=l+(r-l)/2;
// mergesort(arr,l,mid);
// mergesort(arr,mid+1,r);
// merge(arr,l,mid,r);
//     }
// }
// int main()
// {
//  passenger arr[5]={passenger("Moawiz",2,20,1),passenger("zues",2,20,2),passenger("hunain",2,50,1),passenger("hamza",2,30,1),passenger("hasan",2,200,2)};
//  mergesort(arr,0,4);
//  for (int i = 0; i < 5; i++)
// {
//     cout<<arr[i].id<<" ";
//     cout<<arr[i].name<<" ";
//     cout<<arr[i].departuretime<<" ";
//     cout<<arr[i].ticketclass<<" ";
//     cout<<endl;
// }

// return 0;
// }

// class node
// {
// public:
//     int id;
//     int wtime;
//     node* next;
//     node(int id, int wtime)
//     {
//         this->id = id;
//         this->wtime = wtime;
//         next = nullptr;
//     }
// };

// class patient
// {
//     node* head;
// public:
//     patient()
//     {
//         head = nullptr;
//     }
//     void insert(int id, int wtime)
//     {
//         node* newnode = new node(id, wtime);
//         if (head == nullptr)
//         {
//             head = newnode;
//             return;
//         }
//         node* current = head;
//         while (current->next != nullptr)
//         {
//             current = current->next;
//         }
//         current->next = newnode;
//         return;
//     }
//     void display()
//     {
//         node* current = head;
//         while (current != nullptr)
//         {
//             cout << current->id << " " << current->wtime << " " << endl;
//             current = current->next;
//         }
//     }
//     node* gethead() { return head; }
//     node* gettail()
//     {
//         node* current = head;
//         while (current->next != nullptr)
//         {
//             current = current->next;
//         }
//         return current;
//     }
// };
// node* merge(node* left, node* right)
// {
//     node* result;
//     node* tail;

//     while (left != nullptr && right != nullptr)
//     {
//         node* temp;
//         if (left->wtime >= right->wtime)
//         {
//             temp = left;
//             left = left->next;
//         }
//         if (left->wtime < right->wtime)
//         {
//             temp = right;
//             right = right->next;
//         }
//         if (result == nullptr)
//         {
//             result = temp;
//             tail = temp;
//         }
//         else
//         {
//             tail->next = temp;
//             tail = tail->next;
//         }
//     }
//     while (left != nullptr)
//     {
//         tail->next = left;
//     }
//     while (right != nullptr)
//     {
//         tail->next = right;
//     }
//     return result;
// }
// node* mergesort(node* head)
// {
//     if (head==nullptr || head->next==nullptr)
//     {
//         return head;
//     }

//     node* fast = head;
//     node* slow = head;
//     while (fast != nullptr && fast->next != nullptr)
//     {
//         fast = fast->next->next;
//         slow = slow->next;
//     }
//     node* right=slow->next;
//     slow->next=nullptr;
//     node* left=mergesort(head);
//     right=mergesort(right);

//     return merge(left,right);
// }
// int main()
// {
//     patient p;
//     p.insert(1, 20);
//     p.insert(2, 30);
//     p.insert(3, 23);
//     p.insert(4, 40);
//     p.insert(5, 10);
//     p.display();

// }
int getmax(int arr[], int n)
{
    int max = arr[0];
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    return max;
}
void countingsort(int arr[], int n, int place)
{
    int* arrnew = new int[n];
    for (int i = 0; i < n; i++)
    {
        arrnew[i] = 0;
    }

    int count[10] = { 0 };
    for (int i = 0; i < n; i++)
    {
        int index = (arr[i] / place) % 10;
        count[index]++;
    }
    for (int i = 1; i < 10; i++)
    {
        count[i] = count[i] + count[i - 1];
    }
    for (int i = n - 1; i >= 0; i--)
    {
        int index = (arr[i] / place) % 10;
        arrnew[--count[index]] = arr[i];
    }
    for (int i = 0; i < n; i++)
    {
        arr[i]=arrnew[i];
    }
 delete[] arrnew;
return;
}

void radixsort(int arr[], int n)
{
    int max = getmax(arr, n);
    int pos = 0;
    while (max > 0)
    {
        max /= 10;
        pos++;
    }
    int place = 1;
    for (int i = 0; i < pos; i++)
    {
        countingsort(arr, n, place);
        place *= 10;
    }

}
int main()
{
   const int n=6;
   int arr[n]={122,433,232,12,45,221};
   radixsort(arr,n);
   for (int i = 0; i < n; i++)
   {
     cout<<arr[i]<<" ";
   }
   
    return 0;
}