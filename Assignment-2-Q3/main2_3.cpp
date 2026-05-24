#include <iostream>
#include <vector>
using namespace std;

int floodFill(vector<vector<char>>& grid, int r, int c) {
    if (grid[r][c] != 'w') return 0;
    grid[r][c] = '*';
    return 1
        + floodFill(grid, r - 1, c)
        + floodFill(grid, r + 1, c)
        + floodFill(grid, r, c - 1)
        + floodFill(grid, r, c + 1);
}

int main() {
    int n;
    cout << "Enter grid size n: ";
    while (!(cin >> n) || n <= 0) {
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Invalid size. n must be a positive integer. Try again: ";
    }

    int N = n + 2;
    vector<vector<char>> grid(N, vector<char>(N, 'b'));

    cout << "Enter " << n << " rows of " << n << " chars (w=white, b=black):\n";
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            cin >> grid[i][j];
            if (grid[i][j] != 'w' && grid[i][j] != 'b') {
                cout << "Invalid input. Only 'w' or 'b' allowed. Try again: ";
                cin >> grid[i][j];
            }
        }

    cout << "\nGrid with border:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) cout << grid[i][j] << ' ';
        cout << '\n';
    }

    vector<int> areas;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (grid[i][j] == 'w')
                areas.push_back(floodFill(grid, i, j));

    cout << "\nNumber of white areas: " << areas.size() << "\n";
    cout << "Sizes: ";
    for (int s : areas) cout << s << " ";
    cout << "\n";

    return 0;
}