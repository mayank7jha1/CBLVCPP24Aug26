#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// Class : 4 Self Invoked Functions :
// 1. Constructor:
// 2. Copy Constructor:
// 3. Copy Assignment Operator :
// 4. Destructor:

// 1. Constructor:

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

  // Default Constructor:
  Car() {
    cout << "Inside My Own Constructor" << endl;
    name = "XYZ";
    color = "Violet";
    capacity = 100.2;
    price = 200000;
  }

  // Constructor Overloading:
  //  Parameterised Constuctor:

  Car(string n, string c, double cap, int p) {
    cout << "Inside My Own Parameterised Constructor 01" << endl;
    name = n;
    color = c;
    capacity = cap;
    Set_Price(p);
  }

  Car(string n, string c, double cap) {
    cout << "Inside My Own Parameterised Constructor 02" << endl;
    name = n;
    color = c;
    capacity = cap;
  }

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
  // Default Constructor:
  Car c; // Variable of class Car.
  c.Print();

  Car d("Audi", "Grey", 30.9, 13000);
  d.Print();

  Car e("Alto", "White", 10.3);
  e.Print();

  return 0;
}
