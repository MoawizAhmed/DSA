#include <iostream>
using namespace std;
void problem(int** arr, bool** visited, int N, int x, int y, string ans)
{
    if (x < 0 || y < 0 || x >= N || y >= N || arr[x][y] == 0 || visited[x][y] == true)
    {
        return;
    }
    if (x == N - 1 && y == N - 1 && !visited[x][y])
    {
        cout << ans << endl;
        return;
    }
    visited[x][y] = true;
    problem(arr, visited, N, x, y - 1, ans + 'U');
    problem(arr, visited, N, x, y + 1, ans + 'D');
    problem(arr, visited, N, x - 1, y, ans + 'L');
    problem(arr, visited, N, x + 1, y, ans + 'R');
    visited[x][y] = false;
}

bool issafe(int** arr, int r, int c, int x, int y)
{
    int i;
    int j;
    i = x - 1;
    while (i >= 0)
    {
        if (arr[i][c] == 1)
        {
            return false;
        }
        i--;
    }
    j = y + 1;
    i = x - 1;

    while (i >= 0 && j < c)
    {
        if (arr[i][j] == 1)
        {
            return false;
        }
        j++;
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

        if (issafe(arr, r, c, x, i))
        {
            arr[x][i] = 1;
            queen(arr, r, c, x + 1, y);
            arr[x][i] = 0;
        }
    }
}
int main()
{
    int** arr;
    int N;
    cout << "Enter the number of N" << endl;
    cin >> N;
    arr = new int* [N];
    for (int i = 0; i < N; i++)
    {
        arr[i] = new int[N];
    }
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cout << "Enter ( " << i << " , " << j << " ) value ";
            cin >> arr[i][j];
        }
        cout << endl;
    }
    bool** visited = new bool* [N];
    for (int i = 0; i < N; i++)
    {
        visited[i] = new bool[N];
    }
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            visited[i][j] = false;
        }

    }

    problem(arr, visited, N, 0, 0, "");
    return 0;
}