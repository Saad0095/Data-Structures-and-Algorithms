#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph
{
    int V;
    vector<vector<int>> adj;

public:
    Graph(int V)
    {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v, bool directed = false)
    {
        adj[u].push_back(v);
        if (!directed)
        {
            adj[v].push_back(u);
        }
    }

    void display()
    {
        for (int i = 0; i < V; i++)
        {
            cout << i << " -> ";
            for (int neighbour : adj[i])
            {
                cout << neighbour << " ";
            }
            cout << "\n";
        }
    }

    // Using DFS

    bool isCycleUndirDFS(int u, int parent, vector<bool> &visited)
    {
        visited[u] = true;

        for (int v : adj[u])
        {
            if (!visited[v])
            {
                if (isCycleUndirDFS(v, u, visited))
                    return true;
            }
            else if (v != parent)
            {
                return true;
            }
        }
        return false;
    }

    // Using BFS

    bool isCycleUndirBFS(int src, vector<bool> &visited)
    {
        queue<pair<int, int>> Q;

        Q.push({src , -1});
        visited[src] = true;

        while (Q.size() > 0)
        {
            int u = Q.front().first;
            int parent = Q.front().second;
            Q.pop();

            for (int v : adj[u])
            {
                if (!visited[v])
                {
                    visited[v] = true;
                    Q.push({v, u});
                }
                else if( v!=parent){
                    return true;
                }
            }
        }

        return false;
    }

    bool isCycle()
    {
        // int u = 0;  // For one source point
        vector<bool> visited(V, false);

        for (int i = 0; i < V; i++) // For Unconnected graph
        {
            if (!visited[i])
            {
                // if (isCycleUndirDFS(i, -1, visited)) return true;
                if (isCycleUndirBFS(i, visited))
                    return true;
            }
        }

        return false;
    }
};

int main()
{
    cout << "UNDIRECTED\n";
    Graph g1(5);
    g1.addEdge(0, 1);
    g1.addEdge(1, 2);
    g1.addEdge(2, 0);
    g1.addEdge(1, 3);
    g1.addEdge(2, 4);
    g1.display();

    cout << "\nDIRECTED\n";
    Graph g2(5);
    g2.addEdge(0, 1, true);
    g2.addEdge(1, 2, true);
    g2.addEdge(1, 3, true);
    g2.addEdge(2, 4, true);
    g2.display();

    cout << "\nDFS Cycle Check\n";
    cout << g1.isCycle() << endl;
    cout << g2.isCycle() << endl;
    return 0;
}