#include <climits>
#include <cstring>
#include <iostream>
using namespace std;

// Class : 4 Self Invoked Functions :
// 1. Constructor:
// 2. Copy Constructor:
// 3. Copy Assignment Operator :
// 4. Destructor:

// 2. Copy Constructor:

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
  char *engine; // Dynamic Array:

  // Member Function :

  // Default Constructor:
  Car() {
    cout << "Inside My Own Constructor" << endl;
    name = "XYZ";
    color = "Violet";
    capacity = 100.2;
    price = 200000;
    engine = new char[100];
    engine[0] = 'M';
    engine[1] = 'N';
    engine[2] = 'Q';
    engine[3] = '\0';
  }

  // Constructor Overloading:
  //  Parameterised Constuctor:

  Car(string n, string c, double cap, int p, char *e) {
    cout << "Inside My Own Parameterised Constructor 01" << endl;
    name = n;
    color = c;
    capacity = cap;
    Set_Price(p);
    engine = new char[strlen(e) + 1];
    // for (int i = 0; i < strlen(e); i++) {
    //   engine[i] = e[i];
    // }
    strcpy(engine, e);
  }

  Car(string n, string c, double cap, char *e) {
    cout << "Inside My Own Parameterised Constructor 02" << endl;
    name = n;
    color = c;
    capacity = cap;
    engine = new char[strlen(e) + 1];
    strcpy(engine, e);
  }

  Car(Car &z) {
    cout << "Inside My Own Copy Constructor" << endl;
    name = z.name;
    color = z.color;
    capacity = z.capacity;
    Set_Price(z.price);
    // Shallow Copy:
    // engine = z.engine;

    // Deep Copy :
    engine = new char[100];
    strcpy(engine, z.engine);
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
    cout << "Engine   : " << engine << endl;
    cout << endl << "------------------------------------" << endl;
  }
};

int main() {
  // Default Constructor:
  Car c; // Variable of class Car.
  c.Print();

  Car d("Audi", "Grey", 30.9, 13000, "V8");
  d.Print();

  Car e("Alto", "White", 10.3, "V8");
  e.Print();

  // Copy Constructor:
  // Copy Constructor Can only and only be envoked at the time of
  // object/variable definition.
  Car f(e); // All the data members and member functions of e
            // will be copied to f.
  // Car g = e;
  f.Print(); // By default it uses shallow copy.
  f.color[0] = 'A';
  f.engine[0] = 'Z';

  f.Print();
  e.Print();

  // This is not Copy constructor:
  // Car m; // Default Constructor.
  // m = e; // Copy Assignment Operator.

  return 0;
}
