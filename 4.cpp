#include <iostream>
#include <vector>
#include <climits>

using namespace std;

class GreedyAlgorithms
{
public:
    // ---------- Create Graph ----------
    void createGraph(vector<vector<int>> &graph, int &n)
    {
        int edges;

        cout << "\nEnter number of vertices: ";
        cin >> n;

        graph.assign(n, vector<int>(n, 0));

        cout << "Enter number of edges: ";
        cin >> edges;

        cout << "Enter edges (source destination weight):\n";

        for (int i = 0; i < edges; i++)
        {
            int u, v, w;

            cin >> u >> v >> w;

            graph[u][v] = w;
            graph[v][u] = w; // Undirected graph
        }
    }

    // ---------- Selection Sort ----------
    void selectionSort()
    {
        int n;

        cout << "\nEnter number of elements: ";
        cin >> n;

        vector<int> arr(n);

        cout << "Enter elements:\n";

        for (int i = 0; i < n; i++)
        {
            cin >> arr[i];
        }

        // Selection Sort
        for (int i = 0; i < n - 1; i++)
        {
            int minIndex = i;

            for (int j = i + 1; j < n; j++)
            {
                if (arr[j] < arr[minIndex])
                {
                    minIndex = j;
                }
            }

            swap(arr[i], arr[minIndex]);
        }

        cout << "\nSorted Array:\n";

        for (int x : arr)
        {
            cout << x << " ";
        }

        cout << endl;
    }

    // ---------- Prim's MST ----------
    void primMST()
    {
        vector<vector<int>> graph;

        int n;

        createGraph(graph, n);

        vector<int> key(n, INT_MAX);
        vector<bool> mst(n, false);

        key[0] = 0;

        int totalCost = 0;

        cout << "\nEdges included in MST:\n";

        for (int count = 0; count < n; count++)
        {
            int u = -1;

            for (int i = 0; i < n; i++)
            {
                if (!mst[i] &&
                    (u == -1 || key[i] < key[u]))
                {
                    u = i;
                }
            }

            mst[u] = true;

            totalCost += key[u];

            if (key[u] != 0)
            {
                cout << "Vertex "   << u   << " with cost "  << key[u]<< endl;
            }

            for (int v = 0; v < n; v++)
            {
                if (graph[u][v] &&
                    !mst[v] &&
                    graph[u][v] < key[v])
                {
                    key[v] = graph[u][v];
                }
            }
        }

        cout << "\nMinimum Cost of MST = "  << totalCost << endl;
    }

    // ---------- Dijkstra ----------
    void dijkstra()
    {
        vector<vector<int>> graph;

        int n;

        createGraph(graph, n);

        int source;

        cout << "Enter source vertex: ";
        cin >> source;

        vector<int> dist(n, INT_MAX);
        vector<bool> visited(n, false);

        dist[source] = 0;

        for (int count = 0; count < n - 1; count++)
        {
            int u = -1;

            for (int i = 0; i < n; i++)
            {
                if (!visited[i] &&
                    (u == -1 || dist[i] < dist[u]))
                {
                    u = i;
                }
            }

            visited[u] = true;

            for (int v = 0; v < n; v++)
            {
                if (graph[u][v] &&
                    !visited[v] &&
                    dist[u] != INT_MAX &&
                    dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }

        cout << "\nShortest distances from source vertex:\n";

        for (int i = 0; i < n; i++)
        {
            cout << "Vertex "    << i << " = " << dist[i]  << endl;
        }
    }
};

// ---------- Main ----------
int main()
{
    GreedyAlgorithms obj;

    int choice;

    do
    {
        cout << "\n========== GREEDY ALGORITHMS ==========\n";

        cout << "1. Selection Sort\n";
        cout << "2. Prim's Minimum Spanning Tree\n";
        cout << "3. Dijkstra Shortest Path\n";
        cout << "4. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            obj.selectionSort();
            break;

        case 2:
            obj.primMST();
            break;

        case 3:
            obj.dijkstra();
            break;

        case 4:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}