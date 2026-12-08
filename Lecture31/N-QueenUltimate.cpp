#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
#include <vector>

using namespace std;

bool CanPlace(int row, int col, vector<string> &current, int n) {

  // Check the current row : THis is useless as one row will only have one
  // queen.
  for (int y = 0; y < col; y++) {
    if (current[row][y] == 'Q') {
      return false;
    }
  }

  // Check the Current Column :
  for (int x = 0; x < n; x++) {
    if (current[x][col] == 'Q') {
      return false;
    }
  }

  // Check the left diagonal :
  int x = row, y = col;
  while (x >= 0 and y >= 0) {
    if (current[x][y] == 'Q') {
      return false;
    }
    x--, y--;
  }

  // Check the right diagonal:
  x = row, y = col;
  while (x >= 0 and y < n) {
    if (current[x][y] == 'Q') {
      return false;
    }
    x--, y++;
  }

  return true;
}

bool F(int x, vector<string> &current, vector<vector<string>> &ans, int n) {
  // Current State : F(x): Am I able to put queen from xth row till n-1 th row.
  // Stopping Point :
  if (x == n) {
    // I now have one of the possible configurations and that configuration is
    // current stored in current vector of string.
    ans.push_back(current);
    return false; // Since I want all the possible configurations.
  }

  // Current State : F(x) : Do the task for the xth row and then ask recursion
  // to do the task for the rest of the rows.

  for (int col = 0; col < n; col++) {
    // Current State : F(x)
    // Task : Try to put queen on x,col and then ask recursion to do the rest of
    // the work.

    if (CanPlace(x, col, current, n) == 1) {
      // Now I know I can place queen at x,col so put it and then ask recursion
      // to do the rest of the work.
      current[x][col] = 'Q';
      int SmallUseless = F(x + 1, current, ans, n);
      if (SmallUseless == true) {
        return true;
      }

      // If I am standing here: I now have explored all the paths from x+1.
      // Current State : F(x) :
      // I will try to put queen on a different col :
      // Remove the previous queen first.

      current[x][col] = '.'; // Backtracking
    }
  }

  // If I am standing here : I now have explored all the paths from x,y.
  // Returning to the previous box.

  return false; // I do want to explore rest of the paths.
}

vector<vector<string>> solveNQueens(int n) {
  vector<vector<string>> ans; // This answer is different from the main one,
                              // containers are passed by value.
                              // 3-D structure.

  // ans[i] : One of the configuration: vector<string>
  // current[i] : This will store a row which is a string containing Q and dot.

  // This will store the current one of the configuration of putting the queen.
  // By default I am creating this current vector of string container containing
  // all the boxes as dot.

  // Right Now I have defined this current vector of string with n rows and each
  // row right now contains an empty string.
  vector<string> current(n, ""); // 2-D structure

  // Put n dots in each row of this current vector of string.
  string s(n, '.'); // This is a string of size n where each character is a dot.

  for (int i = 0; i < n; i++) {
    current[i] = s;
  }

  // After this now current has n rows and each row now contains a string of n
  // dots that is we now have a 2-d structure of n*n boxes where each box is a
  // dot.

  bool useless = F(0, current, ans, n);

  return ans;
}

int main() {
  int n;
  cin >> n;

  vector<vector<string>> ans = solveNQueens(n);

  // Varient 01 : Number of Possible Solution.
  cout << ans.size() << endl;

  cout << endl << "---------------------------" << endl;

  // Varient 02 : Is there any Possible Solution.
  if (ans.size() == 0) {
    cout << "No Possible Soluton Exists" << endl;
  } else {
    cout << "Yes, there are Possible Solutions" << endl;
  }

  cout << endl << "---------------------------" << endl;

  // Varient 03 : Print all the possible Solutions :

  // Printing the container using for loop :
  for (int i = 0; i < ans.size(); i++) {
    // ans[i] : vector<string>
    for (int j = 0; j < ans[i].size(); j++) {
      // ans[i][j] : string:
      cout << ans[i][j] << endl;
    }

    // If You are here : You have now printed one of the configuration:
    cout << endl;
  }

  cout << endl << "---------------------------" << endl;

  // Printing the container using for loop :
  // For every element of this container ans that is going to be represented as
  // x do the following task:

  for (vector<string> x : ans) {
    // x : vector<string>
    // For every element of this container x that is going to be represented as
    // y do the following task:
    for (string y : x) {
      // y : string:
      cout << y << endl;
    }

    // I have printed one of the configuration :
    cout << endl;
  }

  return 0;
}
