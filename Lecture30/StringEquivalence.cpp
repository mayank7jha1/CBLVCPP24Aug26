#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

int n;
char output[11];
int count{};

// F(x,mx) : Generate and store all the permutation from [x,n-1] and the max.
// character you can put in xth index is mx.

void F(int x, char mx) {
  // Stopping Point:
  if (x == n) {
    // You have found one Solution:
    output[x] = '\0';
    cout << output << endl;
    count++;
    return;
  }

  // Current State : F(x,mx) :
  for (char ch = 'a'; ch <= mx; ch++) {
    output[x] = ch;
    if (ch == mx) {
      F(x + 1, mx + 1);
    } else {
      F(x + 1, mx);
    }
  }

  return;
}

int main() {
  cin >> n;

  // Recursion From Front:
  // Starting Point :
  F(0, 'a');

  cout << count << endl;

  return 0;
}
