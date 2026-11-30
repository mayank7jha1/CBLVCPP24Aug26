#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
const int N = 1001;
int n, m;
int calorie[N][N]{};
int dp4[N][N]{}; // Maximum Calorie from 0,m-1 to x,y.

// Computations : 1001*1001*1
// Space Complexity : 1001*1001

int main() {
  cin >> n >> m;

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> calorie[i][j];
    }
  }

  for (int x = 0; x < n; x++) {
    for (int y = m - 1; y >= 0; y--) {
      // Current State : F(x,y) : dp4[x][y] :
      if (x == 0 and y == m - 1) {
        dp4[x][y] = calorie[x][y];
        continue;
      }

      if (y == m - 1) {
        dp4[x][y] = dp4[x - 1][y] + calorie[x][y];
        continue;
      }

      if (x == 0) {
        dp4[x][y] = dp4[x][y + 1] + calorie[x][y];
        continue;
      }

      dp4[x][y] = max(dp4[x - 1][y], dp4[x][y + 1]) + calorie[x][y];
    }
  }

  cout << dp4[n - 1][0] << endl;

  return 0;
}
