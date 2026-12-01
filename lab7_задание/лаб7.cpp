#include <iostream>
#include <vector>
#include <list>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <iomanip>
#include <chrono>

using namespace std;

int enter()
{
    int x;
    while (true)
    {
        if (cin >> x)
            return x;

        if (cin.eof())
            exit(0);

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка ввода. Введите целое число: ";
    }
}

void printMatrix(const vector<vector<int>>& G)
{
    int n = G.size();
    cout << "    ";
    for (int j = 0; j < n; j++)
        cout << setw(3) << j + 1;
    cout << endl;

    for (int i = 0; i < n; i++)
    {
        cout << setw(3) << i + 1 << ":";
        for (int j = 0; j < n; j++)
            cout << setw(3) << G[i][j];
        cout << endl;
    }
}

// Задание 1.2. Рекурсивный обход по матрице
void DFS(const vector<vector<int>>& G, vector<bool>& NUM, int v,
    vector<int>& order)
{
    NUM[v] = true;
    order.push_back(v);

    for (int i = 0; i < (int)G.size(); i++)
    {
        if (G[v][i] == 1 && NUM[i] == false)
            DFS(G, NUM, i, order);
    }
}

// Задание 1.3. Рекурсивный обход по спискам
void DFS_list(const vector<list<int>>& adj, vector<bool>& NUM, int v,
    vector<int>& order)
{
    NUM[v] = true;
    order.push_back(v);

    for (int i : adj[v])
    {
        if (NUM[i] == false)
            DFS_list(adj, NUM, i, order);
    }
}

// Задание 2. Нерекурсивный обход
void DFS_stack(const vector<vector<int>>& G, vector<bool>& NUM, int start,
    vector<int>& order, vector<int>& s)
{
    int n = G.size();
    int size = 0;

    NUM[start] = true;
    order.push_back(start);
    s[size++] = start;

    while (size > 0)
    {
        int v = s[size - 1];
        int next = -1;

        for (int i = 0; i < n; i++)
        {
            if (G[v][i] == 1 && NUM[i] == false)
            {
                next = i;
                break;
            }
        }

        if (next != -1)
        {
            NUM[next] = true;
            order.push_back(next);
            s[size++] = next;
        }
        else
        {
            size--;
        }
    }
}

void printResult(const char* title, const vector<int>& order,
    chrono::steady_clock::duration elapsed)
{
    cout << endl << title << ": ";
    for (int v : order)
        cout << v + 1 << " ";

    double timeUs = chrono::duration<double, micro>(elapsed).count();
    cout << endl << "Время обхода: "
        << fixed << setprecision(3) << timeUs << " мкс" << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    int n;
    do
    {
        cout << "Введите количество вершин графа: ";
        n = enter();
        if (n <= 0)
            cout << "Количество вершин должно быть больше 0." << endl;
    } while (n <= 0);

    // Задание 1.1
    vector<vector<int>> G(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            G[i][j] = rand() % 2;
            G[j][i] = G[i][j];
        }
    }

    cout << endl << "Матрица смежности:" << endl;
    printMatrix(G);

    int start;
    do
    {
        cout << "Введите начальную вершину (от 1 до " << n << "): ";
        start = enter();
        if (start < 1 || start > n)
            cout << "Такой вершины нет." << endl;
    } while (start < 1 || start > n);
    start--; 

    vector<bool> NUM(n, false);
    vector<int> order;
    order.reserve(n);

    // Задание 1.2
    auto begin = chrono::steady_clock::now();
    DFS(G, NUM, start, order);
    for (int v = 0; v < n; v++)
    {
        if (NUM[v] == false)
            DFS(G, NUM, v, order);
    }
    auto end = chrono::steady_clock::now();
    printResult("Обход в глубину (рекурсия, матрица смежности)",
        order, end - begin);

    // Задание 1.3
    vector<list<int>> adj(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (G[i][j] == 1)
                adj[i].push_back(j);

    cout << endl << "Списки смежности:" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << setw(3) << i + 1 << ":";
        for (int v : adj[i])
            cout << " " << v + 1;
        cout << endl;
    }

    NUM.assign(n, false);
    order.clear();

    begin = chrono::steady_clock::now();
    DFS_list(adj, NUM, start, order);
    for (int v = 0; v < n; v++)
    {
        if (NUM[v] == false)
            DFS_list(adj, NUM, v, order);
    }
    end = chrono::steady_clock::now();
    printResult("Обход в глубину (рекурсия, списки смежности)",
        order, end - begin);

    // Задание 2
    NUM.assign(n, false);
    order.clear();
    vector<int> s(n);

    begin = chrono::steady_clock::now();
    DFS_stack(G, NUM, start, order, s);
    for (int v = 0; v < n; v++)
    {
        if (NUM[v] == false)
            DFS_stack(G, NUM, v, order, s);
    }
    end = chrono::steady_clock::now();
    printResult("Обход в глубину (без рекурсии, самописный стек, матрица)",
        order, end - begin);

    return 0;
}