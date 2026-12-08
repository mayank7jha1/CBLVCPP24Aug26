#include <algorithm>
#include <climits>
#include <cstring>
#include <iostream>
#include <vector>

using namespace std;

int n;
char grid[11][11]{};    // You can avoid this array also.
bool visited[11][11]{}; // This is because rat can go back also.
int dx[]{0, 0, 1, -1};
int dy[]{1, -1, 0, 0};
int directionLabel[]{'R', 'L', 'D', 'U'};

// x,y ---> (x+dx[i],y+dy[i]) ---> directionLabel[i] : i : [0,3]
// F(x,y) : All the paths from x,y to n,n:

vector<string>
    AllPaths; // This will contain all the paths to reach from 1,1 to
              // n,n. AllPaths[i] : String : AllPaths[i][j] :
              // Character : You will pushback a string in AllPaths
              // vector which represents one way to go from 1,1 to n,n.

string currentpath; // This will store the current path from 1,1 to x,y.

void F(int x, int y) {
  // Current State : F(x,y):
  // Stopping Point :
  if (x == n and y == n) {
    // Current State : F(n,n) : Now I know I have found a path from 1,1 to n,n
    // and that current path is stored in currentpath string variable.
    AllPaths.push_back(currentpath);
    return;
  }

  // I will always go to an unvisited box.
  // Current State : F(x,y) : You are at the box x,y:

  visited[x][y] = 1;

  for (int i = 0; i < 4; i++) {
    // Current Bucket : x,y :
    // You are trying to go to a box : x+dx[i],y+dy[i]

    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx >= 1 and nx <= n and ny >= 1 and ny <= n and visited[nx][ny] == 0) {
      // You can now go to the box nx,ny.
      // Jo direction follow kiya usko current path me store karo and then ask
      // recursion ki aage ka kaaam aap kariye.

      currentpath.push_back(directionLabel[i]);
      F(nx, ny);

      // If I am standing here : Recursion has completed its task to find all
      // the paths from nx,ny to n,m.
      // Now I am again at the current State : F(x,y) :
      // Now I will try to go in a different nx,ny [AS THERE CAN BE 4 VALUES OF
      // NX,NY].
      // Remove the current Direction that you have inserted in current path for
      // the current nx,ny.
      // x,y ---> nx,ny ---> (x,y+1) ---> CurrentPath('R') + F(x,y+1) : When
      // recursion solves F(x,y+1) and you are again at x,y : Mujhe Current me
      // se: 'R' ko remove karna hain then dusra rasta explore karna hain.
      // x,y ----> nx,ny ----> (x,y-1) ----> CurrentPath('L') + F(x,y-1).

      currentpath.pop_back(); // Backtracking
    }
  }

  // When I am here : What does this mean :
  // I have explored all the paths from the current state :F(x,y) :
  // Now I am returning to the previous box which has called the current box.
  // Now since you are going to the prevous box you need to mark this current
  // box as unvisited . why ? because this box should be allowed to revisited
  // from a different path.

  visited[x][y] = 0; // Backtracking
  return;
}

int main() {
  cin >> n;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      cin >> grid[i][j];
      // char ch;
      // cin >> ch;
      // if (ch == '0') {
      //   visited[i][j] = 1;
      // }
      if (grid[i][j] == '0') {
        visited[i][j] = 1;
      }
    }
  }

  // Recursion From Start:
  // Starting Point:
  F(1, 1);

  // If I am here : All the paths from 1,1 to n,n is now stored in AllPaths
  // vector.

  // I am sorting the vector only.
  sort(AllPaths.begin(), AllPaths.end());

  for (int i = 0; i < AllPaths.size(); i++) {
    cout << AllPaths[i] << " ";
  }

  return 0;
}
