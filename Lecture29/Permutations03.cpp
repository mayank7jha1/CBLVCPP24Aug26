#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

void F(string &s, int x) {
  // Stopping Point:
  if (x == s.length()) {
    cout << s << endl;
    return;
  }

  // Current State : F(x):
  for (int i = x; i < s.length(); i++) {
    swap(s[x], s[i]);
    F(s, x + 1);
    swap(s[x], s[i]); // Backtracking:
  }

  return;
}

int main() {
  string s;
  cin >> s;

  // Recursion From Front :
  // Starting Point:
  F(s, 0); // string s is passed by reference.

  return 0;
}
