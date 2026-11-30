#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long
const int N = 101;
int n, m;
int a[N][N]{};
int dp1[N][N]{};
int dp2[N][N]{};

int32_t main() {
  cin >> n >> m;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> a[i][j];
    }
  }

  // Method 01 : Direct dp :
  // dp1[x][y] = dp1[x-1][y]+dp1[x][y-1]-dp1[x-1][y-1].
  // dp1[0][y] = dp1[0][y-1].
  // dp1[x][0] = dp1[x-1][0].
  // dp1[0][0] = a[0][0].

  for (int x = 0; x < n; x++) {
    for (int y = 0; y < m; y++) {
      // Current State : dp[x][y] :
      if (x == 0 and y == 0) {
        dp1[x][y] = a[x][y];
        continue;
      }

      if (x == 0) {
        dp1[x][y] = dp1[x][y - 1] + a[x][y];
        continue;
      }

      if (y == 0) {
        dp1[x][y] = dp1[x - 1][y] + a[x][y];
        continue;
      }

      dp1[x][y] = dp1[x - 1][y] + dp1[x][y - 1] - dp1[x - 1][y - 1] + a[x][y];
    }
  }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cout << dp1[i][j] << " ";
    }
    cout << endl;
  }

  cout << "-------------------------------------------" << endl;

  // Method02 : By resolving all the dimentions one by one.

  // Resolving the row first.
  for (int x = 0; x < n; x++) {
    for (int y = 0; y < m; y++) {
      if (y == 0) {
        dp2[x][y] = a[x][y];
        continue;
      }
      dp2[x][y] = dp2[x][y - 1] + a[x][y];
    }
  }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cout << dp2[i][j] << " ";
    }
    cout << endl;
  }

  cout << "-------------------------------------------" << endl;

  // Resolving the column now:
  for (int y = 0; y < m; y++) {
    for (int x = 0; x < n; x++) {
      if (x == 0) {
        continue;
      }

      dp2[x][y] = dp2[x - 1][y] + dp2[x][y];
    }
  }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cout << dp2[i][j] << " ";
    }
    cout << endl;
  }

  cout << "-------------------------------------------" << endl;

  return 0;
}
