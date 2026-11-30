#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
#define mod 1000000007
int n, m;
char grid[1001][1001]{};
int dp[1001][1001]{};

// dp[x][y] = F(x,y) : Total ways to reach 0,0 from x,y.

int dp2[1001][1001]{}; // Total Ways to reach 0,0 from x,y.
int dp3[1002][1002]{}; // Total ways to reach 0,0 from x-1,y-1.
// dp3[x][y] = F(x-1,y-1):

int F(int x, int y) {
  // Stopping Point:
  if (x < 0 or y < 0 or grid[x][y] == '#') {
    // Current State : F(-1,y) or F(x,-1) or F(x,y) where grid[x][y] is #.
    return 0;
  }

  if (x == 0 and y == 0) {
    // F(0,0) : 1
    return 1;
  }

  // Current State: F(x,y):
  if (dp[x][y] != -1) {
    return dp[x][y];
  }

  // I have come to x,y from x-1,y.
  int Op1 = F(x - 1, y) % mod;

  // I have come to x,y from x,y-1.
  int Op2 = F(x, y - 1) % mod;

  int ans = (Op1 + Op2) % mod;

  return (dp[x][y] = ans);
}

int32_t main() {
  cin >> n >> m;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> grid[i][j];
    }
  }

  memset(dp, -1, sizeof(dp));

  // Recursion From Back :
  // Starting Point:
  int ans = F(n - 1, m - 1);
  cout << ans << endl << "----------------------------" << endl;

  // F(0,0) : 1
  dp2[0][0] = 1;

  for (int x = 0; x < n; x++) {
    for (int y = 0; y < m; y++) {

      // Current State : dp[x][y] = F(x,y):
      int Op1 = 0, Op2 = 0;

      if ((x == 0 and y == 0) or grid[x][y] == '#') {
        continue;
      }

      if (x > 0) {
        Op1 = dp2[x - 1][y] % mod;
      }

      if (y > 0) {
        Op2 = dp2[x][y - 1] % mod;
      }

      // Current State : dp[x][y] = F(x,y):
      int ans = (Op1 + Op2) % mod;
      dp2[x][y] = ans;
    }
  }

  cout << dp2[n - 1][m - 1] << endl << "----------------------------" << endl;

  dp3[1][1] = 1;

  for (int x = 1; x <= n; x++) {
    for (int y = 1; y <= m; y++) {

      // Current State : dp[x][y] = F(x-1,y-1):
      if ((x == 1 and y == 1) or grid[x - 1][y - 1] == '#') {
        continue;
      }

      int Op1 = dp3[x - 1][y] % mod; // You are coming from the top.
      int Op2 = dp3[x][y - 1] % mod; // You are coming from the left.

      // Current State : dp[x][y] = F(x,y):
      int ans = (Op1 + Op2) % mod;
      dp3[x][y] = ans;
    }
  }

  cout << dp3[n][m] << endl << "----------------------------" << endl;

  return 0;
}
