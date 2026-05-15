#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

vector<vector<int>> graph;

void addEdge(int u, int v) {
    graph[u].push_back(v);
    graph[v].push_back(u);
}

void bfsIterative(int start, int V) {
    vector<bool> visited(V + 1, false);
    queue<int> q;

    q.push(start);
    visited[start] = true;

    cout << "BFS Iterative: ";

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        cout << curr << " ";

        for (int neighbour : graph[curr]) {
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }

    cout << endl;
}

void dfsRecursive(int node, vector<bool>& visited) {
    visited[node] = true;

    cout << node << " ";

    for (int neighbour : graph[node]) {
        if (!visited[neighbour]) {
            dfsRecursive(neighbour, visited);
        }
    }
}

void dfsIterative(int start, int V) {
    vector<bool> visited(V + 1, false);
    stack<int> st;

    st.push(start);

    cout << "DFS Iterative: ";

    while (!st.empty()) {
        int curr = st.top();
        st.pop();

        if (!visited[curr]) {
            visited[curr] = true;
            cout << curr << " ";

            for (int neighbour : graph[curr]) {
                if (!visited[neighbour]) {
                    st.push(neighbour);
                }
            }
        }
    }

    cout << endl;
}

int main() {

    int V = 5;
    graph.resize(V + 1);

    addEdge(1, 2);
    addEdge(1, 3);
    addEdge(2, 4);
    addEdge(3, 5);

    bfsIterative(1, V);

    vector<bool> visited(V + 1, false);

    cout << "DFS Recursive: ";
    dfsRecursive(1, visited);
    cout << endl;

    dfsIterative(1, V);

    return 0;
}