#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> adj[100005];
int n, k;

// DFS to calculate the size of a subtree, avoiding node 'exclude'
int dfs(int u, int parent, int exclude) {
    if (u == exclude) return 0;

    int size = 1;
    for (int v : adj[u]) {
        if (v != parent && v != exclude) {
            size += dfs(v, u, exclude);
        }
    }
    return size;
}

// Check if removing node 'u' satisfies the condition
bool checkNode(int u) {
    // For each neighbor of u, calculate the subtree size
    for (int neighbor : adj[u]) {
        int subtreeSize = dfs(neighbor, u, u);
        if (subtreeSize > k) {
            return false;
        }
    }
    return true;
}

int main() {
    cin >> n >> k;

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> validNodes;

    // Check each node
    for (int u = 1; u <= n; u++) {
        if (checkNode(u)) {
            validNodes.push_back(u);
        }
    }

    if (validNodes.empty()) {
        cout << "None" << endl;
    } else {
        // Sort in descending order
        sort(validNodes.begin(), validNodes.end(), greater<int>());
        for (size_t i = 0; i < validNodes.size(); i++) {
            if (i > 0) cout << " ";
            cout << validNodes[i];
        }
        cout << endl;
    }

    return 0;
}
