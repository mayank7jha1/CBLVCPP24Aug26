#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

int n;
int grid[11][11]{}; // This will be treated as the visited matrix.
// grid[x][y] = 0 : You cannot go there.
int Totalboxes{}; // All the boxes where knight can go.

int dx[]{1, 1, 2, 2, -1, -1, -2, -2};
int dy[]{2, -2, 1, -1, 2, -2, 1, -1};

void Input() {
  cin >> n;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cin >> grid[i][j];
      if (grid[i][j] == 1) {
        Totalboxes++;
      }
    }
  }
  return;
}
// F(x,y) : Maximum Number of boxes where the knight is able to travel from x,y.

int F(int x, int y) {
  // There is no Stopping Point Here:

  grid[x][y] = 0; // Marking this x,y as visited.
  int Maxi = 0; // Maximum Number of boxes where the knight can go from here is
                // stored in Maxi.

  // Current State : F(x,y): You are at box x,y:

  for (int i = 0; i < 8; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx >= 0 and nx < n and ny >= 0 and ny < n and grid[nx][ny] == 1) {
      // You can go to this box:
      int SmallAns = F(nx, ny);   // This will tell me the answer
                                  // for the state F(nx,ny):
      Maxi = max(Maxi, SmallAns); // You are taking maximum of all
                                  // the 8 paths from x, y.
    }
  }

  // When you are here : F(x,y) : Now I have the answer for F(x,y) :
  // Since You are returning from this current x,y this box should be allowed to
  // revisit.
  grid[x][y] = 1; // Backtracking:
  return 1 + Maxi;
}

int main() {
  Input();

  // Recursion From Front:
  // Starting Point:
  int ans = F(0, 0);

  cout << Totalboxes - ans << endl;

  return 0;
}
