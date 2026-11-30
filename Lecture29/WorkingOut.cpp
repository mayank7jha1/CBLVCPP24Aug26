#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
const int N = 1001;
int n, m;
int calorie[N][N]{};
int dp1[N][N]{}; // Maximum Cost from x,y to 0,0.
int dp2[N][N]{}; // Maximum Calorie from n-1,m-1 to x,y.
int dp3[N][N]{}; // Maximum Calorie from n-1,0 to x,y.
int dp4[N][N]{}; // Maximum Calorie from 0,m-1 to x,y.

int main() {
  cin >> n >> m;

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> calorie[i][j];
    }
  }

  for (int x = 0; x < n; x++) {
    for (int y = 0; y < m; y++) {
      // Current State : F(x,y) : dp1[x][y] :
      if (x == 0 and y == 0) {
        dp1[x][y] = calorie[x][y];
        continue;
      }

      if (y == 0) {
        dp1[x][y] = dp1[x - 1][y] + calorie[x][y];
        continue;
      }

      if (x == 0) {
        dp1[x][y] = dp1[x][y - 1] + calorie[x][y];
        continue;
      }

      dp1[x][y] = max(dp1[x - 1][y], dp1[x][y - 1]) + calorie[x][y];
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

  // Idea : Go to every potential Common Point x,y i.e [1,1] to [n-2,m-2] and
  // find out the maximum calorie with respect to the current common point and
  // across all the common points find the maximum.

  int ans = INT_MIN; // Across all the x,y maximum answer.
  for (int x = 1; x < n - 1; x++) {
    for (int y = 1; y < m - 1; y++) {
      // Common Point: x,y:
      int value = INT_MIN; // For the current x,y maximum.

      int Op1 = dp1[x][y - 1] + dp2[x][y + 1] + dp3[x + 1][y] + dp4[x - 1][y];
      int Op2 = dp1[x - 1][y] + dp2[x + 1][y] + dp3[x][y - 1] + dp4[x][y + 1];

      value = max(Op1, Op2);

      ans = max(ans, value);
    }
  }

  cout << ans << endl;

  return 0;
}
