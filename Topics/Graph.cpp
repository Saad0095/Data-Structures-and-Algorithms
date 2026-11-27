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

    void addEdge(int u, int v, bool directed = false){
        adj[u].push_back(v);
        if(!directed){
            adj[v].push_back(u);
        }
    }

    void display(){
        for (int i = 0; i < V; i++)
        {
            cout << i << " -> ";
            for(int neighbour: adj[i]){
                cout << neighbour << " ";
            }
            cout << "\n";
        }
    }

    void bfs(){
        queue<int> Q;
        vector<bool> visited(V, false);

        Q.push(0);
        visited[0] = true;

        while(Q.size() > 0){
            int u = Q.front();
            Q.pop();

            cout<< u << " ";
            for(int v : adj[u]){
                if(!visited[v]){
                    visited[v] = true;
                    Q.push(v);
                }
            }
        }

        cout << "\n";
    }

    void dfsHelper(int u, vector<bool> &visited){
        cout << u << " ";
        visited[u] = true;

        for(int v: adj[u]){
            if(!visited[v]){
                dfsHelper(v, visited);
            }
        }
    }

    void dfs(){
        int u = 0;
        vector<bool> visited(V, false);

        dfsHelper(u, visited);
        cout << "\n";
    }
};

int main()
{
    cout << "UNDIRECTED\n";
    Graph g1(5);
    g1.addEdge(0, 1); 
    g1.addEdge(1, 2); 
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

    cout << "\nBFS\n";
    g1.bfs();
    cout << "\nDFS\n";
    g1.dfs();
    return 0;
}