#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

int dp[2002][2002]{};

// dp[x][y] = F(x-1,y-1) : Am I able to match string s from x-1 to 0 and string
// p from y-1 to 0.

bool isMatch(string s, string p) {
  int n = s.length();
  int m = p.length();

  // Both of the string are empty : F(-1,-1) : dp[0][0] : 1
  dp[0][0] = 1;

  // Pattern is Empty: F(x-1,-1) : dp[x][0] for all the values of x : 0
  for (int x = 1; x <= n; x++) {
    // Current State : F(x-1,-1) : dp[x][0]:
    dp[x][0] = 0;
  }

  // Input String is empty: F(-1,y-1) : Depends : dp[0][y]
  for (int y = 1; y <= m; y++) {
    // Current State : F(-1,y-1): You are at y-1th index in string p.
    if (p[y - 1] == '*') {
      dp[0][y] = dp[0][y - 1];
    }
  }

  for (int x = 1; x <= n; x++) {
    for (int y = 1; y <= m; y++) {
      // Current State: F(x-1,y-1) : dp[x][y]:
      // You are at the x-1th index in string s and y-1th index in string p.
      if (s[x - 1] == p[y - 1] or p[y - 1] == '?') {
        dp[x][y] = dp[x - 1][y - 1];
        continue;
      }

      if (p[y - 1] == '*') {
        //* : replaces itself with a empty string.
        int Op1 = dp[x][y - 1];

        //* : replaces itself with single character and *.
        int Op2 = dp[x - 1][y];

        dp[x][y] = (Op1 or Op2);
        continue;
      }

      dp[x][y] = 0;
    }
  }

  // Final : F(n-1,m-1) : dp[n][m]:
  return dp[n][m];
}

int main() {
  string s, p;
  cin >> s >> p;
  cout << isMatch(s, p) << endl;
  return 0;
}
