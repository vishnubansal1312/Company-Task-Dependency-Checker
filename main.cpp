#include <iostream>
#include <vector>
using namespace std;

// Function to perform DFS and detect cycle
bool dfs(int node, vector<vector<int>> &adj, 
         vector<bool> &visited, vector<bool> &recStack) {
    
    // Mark current node as visited
    visited[node] = true;
    
    // Add node to recursion stack
    recStack[node] = true;

    // Visit all neighbors
    for (int neighbor : adj[node]) {
        
        // If neighbor not visited, do DFS
        if (!visited[neighbor]) {
            if (dfs(neighbor, adj, visited, recStack))
                return true;
        }
        
        // If neighbor is in recursion stack → cycle found
        else if (recStack[neighbor]) {
            return true;
        }
    }

    // Remove node from recursion stack
    recStack[node] = false;
    
    return false;
}

int main() {
    int N, E;
    cin >> N >> E;

    // Adjacency list
    vector<vector<int>> adj(N);

    // Input edges
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        
        // Convert to 0-based index
        adj[u - 1].push_back(v - 1);
    }

    vector<bool> visited(N, false);
    vector<bool> recStack(N, false);

    bool cycle = false;

    // Check each node
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            if (dfs(i, adj, visited, recStack)) {
                cycle = true;
                break;
            }
        }
    }

    if (cycle)
        cout << "Cycle Present" << endl;
    else
        cout << "No Cycle" << endl;

    return 0;
}