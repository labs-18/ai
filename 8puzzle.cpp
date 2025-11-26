#include <iostream>
#include <queue>
#include <stack>
#include <set>
#include <vector>
#include <string>
using namespace std;

// Global goal state (will be input by user)
string goal;

// Directions: Up, Down, Left, Right
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

// Convert 1D index to 2D grid coordinates
int row(int idx) { return idx / 3; }
int col(int idx) { return idx % 3; }

// Swap positions i and j in string
string swapPos(const string &s, int i, int j) {
    string newS = s;
    char temp = newS[i];
    newS[i] = newS[j];
    newS[j] = temp;
    return newS;
}

// Generate valid neighbors by moving blank
vector<string> getNeighbours(const string &s) {
    vector<string> result;
    int z = s.find('0');
    int x = row(z);
    int y = col(z);

    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k];
        int ny = y + dy[k];

        if (nx >= 0 && nx < 3 && ny >= 0 && ny < 3) {
            int newIndex = nx * 3 + ny;
            result.push_back(swapPos(s, z, newIndex));
        }
    }
    return result;
}

// BFS Algorithm - finds shortest path
void bfs(const string &start) {
    set<string> visited;
    queue<pair<string, int>> q;

    q.push({start, 0});
    visited.insert(start);

    while (!q.empty()) {
        auto front = q.front();
        q.pop();

        string curr = front.first;
        int depth = front.second;

        if (curr == goal) {
            cout << "Goal reached in " << depth << " moves using BFS.\n";
            return;
        }

        for (auto &next : getNeighbours(curr)) {
            if (!visited.count(next)) {
                visited.insert(next);
                q.push({next, depth + 1});
            }
        }
    }

    cout << "Goal is not reachable using BFS.\n";
}

// DFS Algorithm - explores deep but not optimal moves
void dfs(const string &start) {
    set<string> visited;
    stack<pair<string, int>> st;

    st.push({start, 0});
    visited.insert(start);

    while (!st.empty()) {
        auto top = st.top();
        st.pop();

        string curr = top.first;
        int depth = top.second;

        if (curr == goal) {
            cout << "Goal reached in " << depth << " moves using DFS.\n";
            return;
        }

        for (auto &next : getNeighbours(curr)) {
            if (!visited.count(next)) {
                visited.insert(next);
                st.push({next, depth + 1});
            }
        }
    }
    cout << "Goal is not reachable using DFS.\n";
}

int main() {
    string start = "";
    goal = "";

    cout << "Enter INITIAL 3x3 puzzle (use 0 for blank):\n";
    cout << "Example: 1 2 3 4 5 6 0 7 8\n";
    for (int i = 0; i < 9; i++) {
        int x;
        cin >> x;
        start += char(x + '0');
    }

    cout << "Enter GOAL 3x3 puzzle (use 0 for blank):\n";
    cout << "Example: 1 2 3 4 5 6 7 8 0\n";
    for (int i = 0; i < 9; i++) {
        int x;
        cin >> x;
        goal += char(x + '0');
    }

    bfs(start);
    dfs(start);

    return 0;
}
