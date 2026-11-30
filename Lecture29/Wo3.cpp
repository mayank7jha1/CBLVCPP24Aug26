#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
const int N = 1001;
int n, m;
int calorie[N][N]{};
int dp3[N][N]{}; // Maximum Calorie from n-1,0 to x,y.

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
    for (int y = 0; y < m; y++) {
      // Current State : F(x,y) : dp3[x][y] :
      if (x == n - 1 and y == 0) {
        dp3[x][y] = calorie[x][y];
        continue;
      }

      if (y == 0) {
        dp3[x][y] = dp3[x + 1][y] + calorie[x][y];
        continue;
      }

      if (x == n - 1) {
        dp3[x][y] = dp3[x][y - 1] + calorie[x][y];
        continue;
      }

      dp3[x][y] = max(dp3[x + 1][y], dp3[x][y - 1]) + calorie[x][y];
    }
  }

  cout << dp3[0][m - 1] << endl;

  return 0;
}
