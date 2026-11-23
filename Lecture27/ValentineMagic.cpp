#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
using namespace std;
#define int long long

int n, m;
int a[5005]{}, b[5005]{};
int dp[5005][5005]{};

// F(x,y) : Minimum Absolute difference by choosing boys [x to 0] and some girls
// from [y to 0].

int F(int x, int y) {
  // Stopping Point:
  if (x < 0) {
    // This is a valid path.
    return 0;
  }

  if (y < 0) {
    // This is an invalid path.
    return 1e12;
  }

  if (dp[x][y] != -1) {
    return dp[x][y];
  }

  // Current State : F(x,y):
  // You make pair of the current girl with current boy.
  int Op1 = abs(a[x] - b[y]) + F(x - 1, y - 1);

  // You don't make pair of the current boy and girl and hence nobody makes pair
  // with the current girl.
  int Op2 = 0 + F(x, y - 1);

  // Current State: F(x,y):
  int ans = min(Op1, Op2);

  return (dp[x][y] = ans);
}

int32_t main() {
  cin >> n >> m;
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  for (int i = 0; i < m; i++) {
    cin >> b[i];
  }

  memset(dp, -1, sizeof(dp));

  // Greedy :
  sort(a, a + n);
  sort(b, b + m);

  // Recursion From Back:
  // Starting Point:
  int ans = F(n - 1, m - 1);
  cout << ans << endl;

  return 0;
}

// HW: Write Iterative DP for this.
