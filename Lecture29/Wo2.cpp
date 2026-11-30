#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
const int N = 1001;
int n, m;
int calorie[N][N]{};
int dp2[N][N]{}; // Maximum Calorie from n-1,m-1 to x,y.

// Computations : 1001*1001*1
// Space Complexity : 1001*1001

int main() {
  cin >> n >> m;

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> calorie[i][j];
    }
  }

  for (int x = n - 1; x >= 0; x--) {
    for (int y = m - 1; y >= 0; y--) {
      // Current State : F(x,y) : dp2[x][y] :
      if (x == n - 1 and y == m - 1) {
        dp2[x][y] = calorie[x][y];
        continue;
      }

      if (y == m - 1) {
        dp2[x][y] = dp2[x + 1][y] + calorie[x][y];
        continue;
      }

      if (x == n - 1) {
        dp2[x][y] = dp2[x][y + 1] + calorie[x][y];
        continue;
      }

      dp2[x][y] = max(dp2[x + 1][y], dp2[x][y + 1]) + calorie[x][y];
    }
  }

  cout << dp2[0][0] << endl;

  return 0;
}
