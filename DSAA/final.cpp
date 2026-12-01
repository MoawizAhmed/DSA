#include <iostream>
using namespace std;
// class node
// {
// public:
//     string word;
//     int frequency;
//     node* next;
//     node(string s)
//     {
//         this->word = s;
//         next = nullptr;
//         frequency = 1;
//     }
// };

// class hash
// {
//     node** heads;
//     int capacity;
// public:
//     hash(int capacity)
//     {
//         this->capacity = capacity;
//         heads = new node * [capacity];
//         for (int i = 0; i < capacity; i++)
//         {
//             heads[i]=nullptr;
//         }

//     }
//     int hashfunc(string s)
//     {
//         int sum = 0;
//         for (int i = 0; i < s.length(); i++)
//         {
//             sum += s[i];
//         }
//         return sum % capacity;
//     }
//     void insert(string s)
//     {
//         int hash = hashfunc(s);
//         node* current = heads[hash];
//         while (current != nullptr)
//         {
//             if (current->word == s)
//             {
//                 current->frequency++;
//                 return;
//             }
//             current = current->next;
//         }
//         node* newnode = new node(s);
//         newnode->frequency=1;
//     if (heads[hash] == nullptr)
//     {
//         heads[hash] = newnode;
//         return;
//     }
//         node* temp=heads[hash];
//         while(temp->next!=nullptr )
//         {
//             temp=temp->next;
//         }
//         temp->next=newnode;
//     }
//     void remove(string s)
//     {
//         int hash = hashfunc(s);
//         node* parent = nullptr;
//         node* current = heads[hash];
//         while (current != nullptr && current->word != s)
//         {
//             parent = current;
//             current = current->next;
//         }
//         if (current == nullptr)
//         {
//             cout << "No such word exists!" << endl;
//             return;
//         }
//         if (parent == nullptr)
//         {
//             if (heads[hash]->frequency != 1)
//             {
//                 heads[hash]->frequency--;
//             }
//             else
//             {
//                 node* temp = heads[hash];
//                 heads[hash] = heads[hash]->next;
//                 delete temp;
//             }
//             return;
//         }
//         if (current->frequency != 1)
//         {
//             current->frequency--;
//             return;
//         }
//         parent->next = current->next;
//         delete current;
//         return;
//     }
//     void display()
//     {
//         for (int i = 0; i < capacity; i++)
//         {
//             cout<<i<<"  ";
//             node* temp=heads[i];
//             while(temp!=nullptr)
//             {
//                 cout<<"WORD: "<<temp->word<<"FREQUENCY: "<<temp->frequency<<endl;
//                 temp=temp->next;
//             }
//         }

//     }
//     void search(string s)
//     {
//     int hash=hashfunc(s);
//     node* current=heads[hash];
//     while(current!=nullptr && current->word!=s)
//     {
//         current=current->next;
//     }
//     if (current==nullptr)
//     {
//         cout<<"No such word exists"<<endl;
//         return ;
//     }
//     cout<<"Frequency of "<< current->word<<" is "<<current->frequency<<endl;
//     }

//     int totalcount()
//     {
//         int total=0;
//         for (int i = 0; i < capacity; i++)
//         {
//             node* current=heads[i];
//             while(current!=nullptr)
//             {
//                 total++;
//                 current=current->next;
//             }
//         }
//         return total;
//     }
//     string mostfrequentword()
//     {
//         int maxfreq=0;
//         string mfword;
//         for (int i = 0; i < capacity; i++)
//         {
//             node* current=heads[i];
//             while(current!=nullptr)
//             {
//                 if (current->frequency>maxfreq)
//                 {
//                     maxfreq=current->frequency;
//                     mfword=current->word;
//                 }
//                 current=current->next;
//             }
//         }
//         return mfword;        
//     }
// };
// void fun(int rows,int cols,int n,int **arr,bool **visited,int &count,string path)
// {
// if(rows < 0 || cols < 0 ||
//     rows >= n || cols >= n ||
//     arr[rows][cols] == 0 ||
//     visited[rows][cols] == true)
// {
//     return;
// }

// if (rows==n-1 && cols==n-1 && visited[rows][cols]!=true)
// {
//     cout<<path<<endl;
//     count++;
//     return;
// }
// visited[rows][cols]=true;
// fun(rows-1,cols,n,arr,visited,count,path+'U');
// fun(rows+1,cols,n,arr,visited,count,path+'D');
// fun(rows,cols+1,n,arr,visited,count,path+'R');
// fun(rows,cols-1,n,arr,visited,count,path+'L');
// visited[rows][cols]=false;
// }

// bool issafe(char **arr,bool **placed,int r,int c,int x,int y)
// {
//   int i=x-1;int j=y;
//   while (i>=0)
//   {
//     if(arr[i][j]!='-' || placed[i][j]==true)
//     {
//         return false;
//     }
//     i--;
//   }
//   i=x,j=y-1;
//   while(j>=0)
//   {
//     if (arr[i][j]!='-' || placed[i][j]==true)
//     {
//         return false;
//     }
//     j--;
//   }
//   i=x-1,j=y-1;
//   while (i>=0 && j>=0)
//   {
//     if (arr[i][j]!='-' || placed[i][j]==true)
//     {
//         return false;
//     }
    
//     i--;
//     j--;
//   }
//   return true;
// }

// void solve(int r,int c,int x,int y,char **arr,bool **placed,int &count)
// {
// if (x==r)
// {
//   count++;
//   for (int i = 0; i < r; i++)
//   {
//     for (int j = 0; j < c; j++)
//     {
//         cout<<arr[i][j]<<" ";
//     }
//     cout<<endl;
//   }
//   cout<<"================";
//   return;
// }

// for (int i = 0; i < c; i++)
// {
//     if(issafe(arr,placed,r,c,x,i))
//     {
//     arr[x][i]='T';
//     placed[x][i]=true;
//     solve(r,c,x+1,y,arr,placed,count);
//     arr[x][i]='-';
//     placed[x][i]=false;
//     }   
// }
// }
// bool valid(int temp[],int N,int S)
// {
//     int sum=0;
// for (int i = 0; i < N; i++)
// {
//     sum+=temp[i];
// }
// if (sum!=S)
// {
//     return false;
// }
// return true;
// }

// void solve(int arr[],int temp[],int S,int n,int count,int index)
// {
//     if (index==n)
//     {
//         return;
//     }
    
//    if (valid(temp,count,S))
//    {
//      for (int i = 0; i < count; i++)
//      {
//         cout<<temp[i]<<" ";
//      }
//      cout<<endl;
//      return;
//    }
   

//     temp[count]=arr[index];
     
//     solve(arr,temp,S,n,count+1,index+1);

//     solve(arr,temp,S,n,count,index+1);

   
// }
int main()
{

//     int **arr;
//     bool **visited;
//     int n;
//     cout<<"Enter the number of rows and columns"<<endl;
//     cin>>n;
//     arr=new int*[n];
//     for (int i = 0; i < n; i++)
//     {
//         arr[i]=new int[n];
//     }
//     visited=new bool*[n];
//     for (int i = 0; i < n; i++)
//     {
//         visited[i]=new bool[n];
//     }    
//     for (int i = 0; i < n; i++)
//     {
//        for (int j = 0; j < n; j++)
//        {
//          cout<<"Enter ("<<i<<" , "<<j<<" ) element"<<endl;
//          cin>>arr[i][j];
//        }
//     }
//     for (int i = 0; i < n; i++)
//     {
//        for (int j = 0; j < n; j++)
//        {
//          visited[i][j]=false;
//        }
//     }
//     int count=0;
//   fun(0,0,n,arr,visited,count,"");
//   cout<<count;
//     for (int i = 0; i < n; i++)
//     {
//         delete[] arr[i];
//     }
//     for (int i = 0; i < n; i++)
//     {
//         delete[] visited[i];
//     }
//     delete[] visited;
//     delete[] arr;
      
// char **arr;
// bool **placed;
// int r;
// int c;
//      cout<<"Enter the number of rows :"<<endl;
//      cin>>r;
//      cout<<"Enter the number of columns"<<endl;
//      cin>>c;
//      arr=new char*[r];
//      for (int i = 0; i < r; i++)
//      {
//          arr[i]=new char[c];
//      }
//      placed=new bool*[r];
//      for (int i = 0; i < r; i++)
//      {
//          placed[i]=new bool[c];
//      }    
//      for (int i = 0; i < r; i++)
//      {
//         for (int j = 0; j < c; j++)
//         {
//           arr[i][j]='-';
//         }
//      }
//      for (int i = 0; i < r; i++)
//      {
//         for (int j = 0; j < c; j++)
//         {
//           placed[i][j]=false;
//         }
//      }
// int count=0;
//      solve(r,c,0,0,arr,placed,count);
//      for (int i = 0; i < r; i++)
//      {
//          delete[] arr[i];
//      }
//      for (int i = 0; i < r; i++)
//      {
//          delete[] placed[i];
//      }
//      delete[] placed;
//      delete[] arr;

// int arr[5]={1,2,4,5,2};
// int S=5;
// int temp[5];
// solve(arr,temp,S,5,0,0);
    return 0;
}