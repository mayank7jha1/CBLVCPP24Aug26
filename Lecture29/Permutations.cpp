#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

string s;

void F(int x) {
  // Stopping Point:
  if (x == s.length()) {
    cout << s << endl;
    return;
  }

  // Current State : F(x):
  for (int i = x; i < s.length(); i++) {
    swap(s[x], s[i]); // Task :
    F(x + 1);

    // When I am here : My recursion has completed its work.
    // I am returning from this state :

    swap(s[x], s[i]); // Backtracking:
  }

  return;
}

int main() {
  cin >> s;

  // Recursion From Front :
  // Starting Point:
  F(0);

  return 0;
}
