#include <climits>
#include <cstring>
#include <ios>
#include <iostream>
using namespace std;
const int N = 1e3 + 3;
int n, m;
char grid[N][N]{};
bool visited[N][N]{}; // Since We only need a single rightmost path and if you
                      // ever have been to a box and there is no need for you to
                      // revisit that box again as there is no path to
                      // destination from that box,if there had been a path you
                      // would have found it in the first go only.
bool solution[N][N]{};

// F(x,y) : Am I Able to find a rightmost path from x,y to n,m?

bool F(int x, int y) {
  // Stopping Point :
  if (x == n and y == m) {
    // You have found a path:
    // Print the solution matrix.
    solution[x][y] = 1;
    for (int x = 1; x <= n; x++) {
      for (int y = 1; y <= m; y++) {
        cout << solution[x][y] << " ";
      }
      cout << endl;
    }

    cout << endl << "-----------------------------" << endl;

    // Since Mujhe saare raste print karne hain even though mujhe ek rasta mil
    // gaya hain mujhe ab dusra rasta bhi find karna hain.
    return false;
  }

  // Current State : F(x,y) :
  visited[x][y] = 1;
  solution[x][y] = 1;

  // Try to find a right path from the current x,y.
  if (y + 1 <= m and visited[x][y + 1] == 0) {
    // I will ask recursion to try to find a path from x,y+1.
    bool rightans = F(x, y + 1); // This will return either true or false.
  }

  // Try to find a down path from the current x,y.
  if (x + 1 <= n and visited[x + 1][y] == 0) {
    // I will ask recursion to try to find a path from x+1,y.
    bool downans = F(x + 1, y); // This will return either true or false.
  }

  // If You are standing here ? WHat does that mean :
  //  You were not able to find a path in the right direction as well
  //  as in the down direction.
  // There is no possible path from the current x,y.

  // Your Assumption that this box is part of the solution is wrong.
  visited[x][y] = 0;  // Because you want to print all the paths.
  solution[x][y] = 0; // Backtracking
  return false;       // Current State ka answer false hain.
}

int main() {
  cin >> n >> m;
  for (int x = 1; x <= n; x++) {
    for (int y = 1; y <= m; y++) {
      cin >> grid[x][y];
      if (grid[x][y] == 'X') {
        visited[x][y] = 1;
      }
    }
  }

  // Recursion From Start:
  // Starting Point:
  bool useless = F(1, 1);

  cout << endl << "----------------------------" << endl;
  cout << useless << endl;

  return 0;
}
