#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

int main() {
  int x{10};
  int *xptr = new int{20};
  delete xptr;

  int a[5];
  int *b = new int[5]{3, 2, 1, 3};

  for (int i = 0; i < 4; i++) {
    cout << b[i] << endl;
  }

  delete[] b;
  b = new int[]{4, 5, 2, 1, 1, 1, 5, 6};

  return 0;
}
