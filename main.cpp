#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> adj[100005];
int n, k;
int subtreeSize[100005];

// DFS to calculate subtree sizes rooted at node 1
void calcSubtreeSize(int u, int parent) {
    subtreeSize[u] = 1;
    for (int v : adj[u]) {
        if (v != parent) {
            calcSubtreeSize(v, u);
            subtreeSize[u] += subtreeSize[v];
        }
    }
}

// Check if removing node 'u' satisfies the condition
// parent is the parent of u in the rooted tree
bool checkNode(int u, int parent) {
    // Check all children subtrees
    for (int v : adj[u]) {
        if (v != parent) {
            // v is a child of u, check its subtree size
            if (subtreeSize[v] > k) {
                return false;
            }
        }
    }

    // Check the "parent" component (if u is not the root)
    if (parent != -1) {
        int parentComponentSize = n - subtreeSize[u];
        if (parentComponentSize > k) {
            return false;
        }
    }

    return true;
}

// DFS to check all nodes
void checkAllNodes(int u, int parent, vector<int>& validNodes) {
    if (checkNode(u, parent)) {
        validNodes.push_back(u);
    }

    for (int v : adj[u]) {
        if (v != parent) {
            checkAllNodes(v, u, validNodes);
        }
    }
}

int main() {
    cin >> n >> k;

    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Root the tree at node 1 and calculate subtree sizes
    calcSubtreeSize(1, -1);

    vector<int> validNodes;

    // Check all nodes
    checkAllNodes(1, -1, validNodes);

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
