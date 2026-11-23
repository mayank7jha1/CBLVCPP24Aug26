#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>

using namespace std;

// Iterative DP : From the front:
int dp[3001][3001]{}; // Shifted DP array.

// State Definition :
// dp[x][y] = F(x-1,y-1) : lcs in string s from [0,x-1] and string t from
// [0,y-1].

int main() {
  string s, t;
  cin >> s >> t;
  int n = s.length();
  int m = t.length();

  for (int x = 1; x <= n; x++) {
    for (int y = 1; y <= m; y++) {

      // Current State : dp[x][y] : F(x-1,y-1) :
      if (s[x - 1] == t[y - 1]) {
        // Current State : dp[x][y] = F(x-1,y-1)
        int ans = 1 + dp[x - 1][y - 1];

        dp[x][y] = ans;
        continue;
      }

      // Current State : dp[x][y] = F(x-1,y-1) where s[x-1] and t[y-1] are not
      // equal.

      // We are not taking t[y-1] character in my answer.
      int Op1 = dp[x][y - 1];

      // We are not taking s[x-1] character in my answer.
      int Op2 = dp[x - 1][y];

      // Current State : dp[x][y] = F(x-1,y-1):
      int ans = max(Op1, Op2);

      dp[x][y] = ans;
    }
  }

  // Now I know the length LCS for string s and t that is stored in dp[n][m].
  // Now I want to generate the LCS String.

  string final{""};
  int i = n,
      j = m; // s string goes from 0 to n-1 and t string goes from 0 to m-1.

  int LengthLCS = dp[n][m];

  // Idea : I am Iterating over the strings and generating the final LCS string
  // by going in an single path.

  while (i > 0 and j > 0) {

    if (s[i - 1] == t[j - 1]) {
      // This character will definedly be part of lcs.
      final.push_back(s[i - 1]);
      i--, j--;
    } else {
      // s[i-1]!=t[j-1]: Now I have two paths and I have to decide which path to
      // follow as I want to get the longest length lcs string.

      // Current State : F(i-1,j-1) whose answer is stored in dp[i][j].
      // My paths are  : P1 : where I don't take the i-1th character . Its
      // answer is stored in F(i-2,j-1) : dp[i-1][j].
      //  P2 : Where I don't take the j-1th character. Its
      // answer is stored in F(i-1,j-2) : dp[i][j-1].

      // How Do I decide which path to follow? That will be decided by dp.

      if (dp[i - 1][j] > dp[i][j - 1]) {
        // Current State : F(i-1,j-1) :
        // P1 : F(i-2,j-1) : dp[i-1][j] :   i-1th character ko nahi leta.
        // P2 : F(i-1,j-2) : dp[i][j-1] :   j-1th character ko nahi leta.
        // If I am here:
        // dp[i-1][j] > dp[i][j-1] : Meaning I am able to create
        // Longer lcs from path 1. Main path 1 par jana chahunga.

        j--;
      } else {
        i--;
      }
    }
  }

  // You will have string lcs in reverse order.
  reverse(final.begin(), final.end());

  cout << LengthLCS << endl;
  cout << final << endl;

  return 0;
}
