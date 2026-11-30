#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
const int N = 1001;
int n, m;
int calorie[N][N]{};
int dp[N][N]{};
int dp1[N][N]{};

// dp[x][y] = F(x,y) : Maximum Cost from x,y to 0,0.
// dp1[x][y] = F(x,y) : Maximum Cost from x,y to 0,0.

// Computations : 1001*1001*1
// Space Complexity : 1001*1001

int F(int x, int y) {
  // Current State : F(x,y):

  // You are at the destination.
  if (x == 0 and y == 0) {
    return calorie[0][0];
  }

  // You are at first row.
  if (x == 0) {
    return F(x, y - 1) + calorie[x][y];
  }

  // You are at first column.
  if (y == 0) {
    return F(x - 1, y) + calorie[x][y];
  }

  if (dp[x][y] != -1) {
    return dp[x][y];
  }

  // Current State : F(x,y): You are at the box x,y.
  int Op1 =
      F(x - 1, y) + calorie[x][y]; // You have reached x,y from above (x-1,y).

  int Op2 =
      F(x, y - 1) + calorie[x][y]; // You have reached x,y from left (x,y-1).

  // Current State : F(x,y): Now I know the answer answer for state F(x-1,y) and
  // F(x,y-1) which path should I prefer?

  int ans = max(Op1, Op2);
  return (dp[x][y] = ans); // This is my answer for the current state F(x,y).
}

int main() {
  cin >> n >> m;

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> calorie[i][j];
    }
  }

  memset(dp, -1, sizeof(dp));

  // Recursion from Back:
  // Starting Point:
  int ans = F(n - 1, m - 1);
  cout << ans << endl << "--------------------------------" << endl;

  // Recursion from Back = Iteration from Front.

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

  cout << dp[n - 1][m - 1] << endl;

  return 0;
}
