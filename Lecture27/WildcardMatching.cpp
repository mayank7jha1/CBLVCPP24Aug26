#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// F(x,y) : Am I able to match string s[x,0] and string t[y,0].

// dp[x][y] = F(x,y):

int dp[2001][2001]{};

bool F(string &s, string &p, int x, int y) {
  // Stopping Point:
  // When Both the strings are empty:
  if (x < 0 and y < 0) {
    // Current State: F(-1,-1) : 1
    return 1;
  }

  // When Pattern is empty:
  if (y < 0 and x >= 0) {
    // Current State : F(x,-1) : 0
    return 0;
  }

  // When your input string is empty:
  if (x < 0 and y >= 0) {

    // Current You are at the xth index in s and yth index
    //  in p string.

    if (p[y] != '*') {
      return 0;
    }

    return F(s, p, x, y - 1);

    //     while (y >= 0) {
    //       if (p[y] != '*') {
    //         return 0;
    //       }
    //       y--;
    //     }
    //
    //     return 1;
  }

  // Current State : F(x,y):

  if (dp[x][y] != -1) {
    return dp[x][y];
  }

  if (s[x] == p[y] or p[y] == '?') {
    return (dp[x][y] = F(s, p, x - 1, y - 1));
  }

  if (p[y] == '*') {
    //* : replaces itself with a empty string.
    int Op1 = F(s, p, x, y - 1);

    //* : replaces itself with single character and *.
    int Op2 = F(s, p, x - 1, y);

    return (dp[x][y] = (Op1 or Op2));
  }

  return dp[x][y] = 0;
}

bool isMatch(string s, string p) {
  memset(dp, -1, sizeof(dp));
  return F(s, p, s.length() - 1, p.length() - 1);
}

int main() {
  string s, p;
  cin >> s >> p;

  cout << isMatch(s, p) << endl;

  return 0;
}
