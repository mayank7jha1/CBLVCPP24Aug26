#include <algorithm>
#include <climits>
#include <cstdint>
#include <cstring>
#include <iostream>

using namespace std;
#define int long long
int dp[1001][1001]{};
int a[1001][1001]{};
int n, m;

int32_t main() {

  cin >> n >> m;
  while (m--) {
    int x, y;
    cin >> x >> y;
    x--, y--; // because we are dealing every thing in zero based index.
    a[x][y] = 1;
  }

  // Resolving the row first.
  for (int x = 0; x < n; x++) {
    for (int y = 0; y < n; y++) {
      if (y == 0) {
        dp[x][y] = a[x][y];
        continue;
      }
      dp[x][y] = dp[x][y - 1] + a[x][y];
    }
  }

  // Resolving the column now:
  for (int y = 0; y < n; y++) {
    for (int x = 0; x < n; x++) {
      if (x == 0) {
        continue;
      }

      dp[x][y] = dp[x - 1][y] + dp[x][y];
    }
  }

//   for (int i = 0; i < n; i++) {
//     for (int j = 0; j < n; j++) {
//       cout << dp[i][j] << " ";
//     }
//     cout << endl;
//   }
// 
//   cout << "-------------------------------------------" << endl;

  int ans = INT_MIN;

  for (int x = 0; x < n; x++) {
    for (int y = 0; y < n; y++) {

      // Current Divison is on x,y co-ordinates :
      int Part01 = dp[x][y];
      int Part02 = dp[n - 1][y] - Part01;
      int Part03 = dp[x][n - 1] - Part01;
      int Part04 = dp[n - 1][n - 1] - Part01 - Part02 - Part03;

      int mine = min({Part01, Part02, Part03, Part04});

      // For Every value of x,y we want the maximum.
      ans = max(ans, mine);
    }
  }

  cout << ans << endl;
  return 0;
}
