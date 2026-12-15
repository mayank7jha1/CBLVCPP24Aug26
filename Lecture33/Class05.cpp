#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// Getters and Setters:

//  User Defined Data Type :
class Car {
  // Data Members :
private:
  int price = 100000; // I have made price as private as I don't want people
                      // outside the class to change its value.

public:
  string name;
  double capacity;
  string color;

  // Member Function :
  int Get_Price() { return price; }

  void Set_Price(int x) {
    if (x > 70000) {
      price = x;
    } else {
      price = 70000;
    }
  }

  void Print() {
    cout << "Name     : " << name << endl;
    cout << "Color    : " << color << endl;
    cout << "Capacity : " << capacity << endl;
    cout << "Price    : " << price << endl;
    cout << endl << "------------------------------------" << endl;
  }
};

int main() {
  Car c; // Variable of class Car.

  c.name = "BMW";
  c.color = "Black";
  c.capacity = 40.2;

  // cout << c.name << endl;
  // cout << c.color << endl;
  // cout << c.capacity << endl;
  // cout << c.price << endl; // Sometimes I do want to access some of the
  // privately held data members outside the class.
  c.Set_Price(95000);
  c.Print();

  return 0;
}
