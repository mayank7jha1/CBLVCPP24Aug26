#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// User Defined Data Type :
class Car {
  // Data Members :
private:
  string name;
  double capacity;
  int price;

public:
  string color;
};

int main() {

  // Every variable/object of this class Car/Data type Car will have all the
  // same attributes with different values.
  Car c;

  // cout << c << endl; // This is going to give us an error.
  // In C++ if you want to access any data member/ member function of a class
  // through an variable/object : you can do with the help dot operator.

  c.color = "Black"; // This is going to give you an error:
  // Be default every data member and member function is private that means you
  // cannot access them outside the class.

  cout << c.color << endl;

  int x;
  cout << x << endl;
  return 0;
}
