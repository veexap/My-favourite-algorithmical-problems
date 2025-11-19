#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <set>
#include <algorithm>

using namespace std;

pair<int, vector<int>> dfs_with_parents(int start, const vector<vector<int>>& g, bool flag, const set<int>& diameter_set) {
    int n = g.size();
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);
    stack<tuple<int, int, int>> s;
    s.emplace(start, -1, 0);
    int max_dist = 0;
    int max_node = start;

    while (s.size() > 0) {
        auto [node, par, dist] = s.top();
        s.pop();
        if (visited[node]) continue;
        visited[node] = true;
        parent[node] = par;
        if (dist > max_dist) {
            max_dist = dist;
            max_node = node;
        }
        for (int neighbor : g[node]) {
            if (neighbor != par) {
                if (!flag || (flag && diameter_set.count(neighbor) == 0)) {
                    s.emplace(neighbor, node, dist + 1);
                }
            }
        }
    }
    return {max_node, parent};
}

vector<int> find_diameter_path(int start, const vector<vector<int>>& g, bool flag, const set<int>& diameter_set) {
    auto [u, parent_u] = dfs_with_parents(start, g, flag, diameter_set);
    auto [v, parent_v] = dfs_with_parents(u, g, flag, diameter_set);
    vector<int> path;
    int current = v;
    while (current != -1) {
        path.push_back(current);
        current = parent_v[current];
    }
    reverse(path.begin(), path.end());
    return path;
}

int get_tree_depth_iterative(const vector<vector<int>>& g, int start, const set<int>& diameter_set) {
    vector<bool> visited(g.size(), false);
    stack<pair<int, int>> s;
    s.emplace(start, 0);
    int max_depth = 0;
    while (!s.empty()) {
        auto [node, depth] = s.top();
        s.pop();
        if (visited[node]) continue;
        visited[node] = true;
        if (depth > max_depth) max_depth = depth;

        for (int neighbor : g[node]) {
            if (!visited[neighbor] && diameter_set.count(neighbor) == 0) {
                s.emplace(neighbor, depth + 1);
            }
        }
    }
    return max_depth;
}

int main() {
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    auto [u, parent_u] = dfs_with_parents(1, g, false, {});
    auto [v, parent_v] = dfs_with_parents(u, g, false, {});
    vector<int> diameter_path;
    int current = v;
    while (current != -1) {
        diameter_path.push_back(current);
        current = parent_v[current];
    }
    reverse(diameter_path.begin(), diameter_path.end());
    set<int> diameter_set(diameter_path.begin(), diameter_path.end());
    vector<int> data;
    for (int v : diameter_path) {
        data.push_back(get_tree_depth_iterative(g, v, diameter_set));
    }
    vector<long long> answers;
    long long answer;
    if (n < 500) {
        vector<int> subtree_sizes;
        for (int v : diameter_path) {
            vector<int> max_path_in_subtree;
            for (int neighbor : g[v]) {
                if (diameter_set.count(neighbor) == 0) {
                    vector<int> path = find_diameter_path(neighbor, g, true, diameter_set);
                    if (path.size() > max_path_in_subtree.size()) {
                        max_path_in_subtree = path;
                    }
                }
            }
            if (!max_path_in_subtree.empty()) {
                if (max_path_in_subtree[0] == v) {
                    subtree_sizes.push_back(max((int)max_path_in_subtree.size() - 2, 0));
                } else {
                    subtree_sizes.push_back((int)max_path_in_subtree.size() - 1);
                }
            } else {
                subtree_sizes.push_back(0);
            }
        }

        long long max_subtree = 0;
        for (int sz : subtree_sizes) {
            if (sz > max_subtree) max_subtree = sz;
        }
        answers.push_back(max_subtree * (long long)(diameter_path.size() - 1));
        answer = max_subtree * (long long)(diameter_path.size() - 1);
    }
    for (size_t i = 0; i < diameter_path.size(); i++) {
        for (size_t j = 0; j < i; j++) {
            long long val = (long long)(data[j] + j) * (data[i] + (diameter_path.size() - 1 - i));
            if (val > answer) {
                answer = val;
            }
        }
    }

    cout << answer;

    return 0;
}
