#include <iostream>
#include <queue>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <string>

using namespace std;

struct State {
    string board;
    int g, h;
    string path;

    int f() const {
        return g + h;
    }
};

struct Compare {
    bool operator()(const State& a, const State& b) const {
        return a.f() > b.f();
    }
};

int heuristic(const string& board) {
    int distance = 0;

    for (int i = 0; i < 9; i++) {
        if (board[i] == '0')
            continue;

        int value = board[i] - '1';

        int currentRow = i / 3;
        int currentCol = i % 3;

        int goalRow = value / 3;
        int goalCol = value % 3;

        distance += abs(currentRow - goalRow)
                  + abs(currentCol - goalCol);
    }

    return distance;
}

bool solvable(const string& board) {
    int inversions = 0;

    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 9; j++) {
            if (board[i] != '0' && board[j] != '0'
                && board[i] > board[j])
                inversions++;
        }
    }

    return inversions % 2 == 0;
}

void solve(const string& start) {
    const string goal = "123456780";

    if (!solvable(start)) {
        cout << "Puzzle is not solvable.\n";
        return;
    }

    priority_queue<State, vector<State>, Compare> pq;

    unordered_map<string, int> best;

    pq.push({start, 0, heuristic(start), ""});
    best[start] = 0;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    char moves[] = {'U', 'D', 'L', 'R'};

    while (!pq.empty()) {
        State current = pq.top();
        pq.pop();

        if (current.g != best[current.board])
            continue;

        if (current.board == goal) {
            cout << "\nSolution found!\n";
            cout << "Moves: " << current.path << "\n";
            cout << "Total moves: " << current.g << "\n";
            return;
        }

        int zero = current.board.find('0');

        int row = zero / 3;
        int col = zero % 3;

        for (int i = 0; i < 4; i++) {
            int nr = row + dr[i];
            int nc = col + dc[i];

            if (nr < 0 || nr >= 3 || nc < 0 || nc >= 3)
                continue;

            string next = current.board;

            swap(next[zero], next[nr * 3 + nc]);

            int newG = current.g + 1;

            if (!best.count(next) || newG < best[next]) {
                best[next] = newG;

                pq.push({
                    next,
                    newG,
                    heuristic(next),
                    current.path + moves[i]
                });
            }
        }
    }

    cout << "No solution found.\n";
}

int main() {
    string start;

    cout << "Enter puzzle as 9 digits (0 represents blank): ";
    cin >> start;

    if (start.size() != 9 ||
        !all_of(start.begin(), start.end(),
            [](char c) { return c >= '0' && c <= '8'; })) {
        cout << "Invalid puzzle.\n";
        return 1;
    }

    string sorted = start;
    sort(sorted.begin(), sorted.end());

    if (sorted != "012345678") {
        cout << "Each digit from 0 to 8 must appear exactly once.\n";
        return 1;
    }

    solve(start);

    return 0;
}
