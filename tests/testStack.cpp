#include <iostream>
#include "../src/Structures.cpp"
using namespace std;

int main() {
    Stack<int> s;

    s.push(10);
    s.push(20);
    s.push(30);

    s.isEmpty();

    cout << "Top element: " << s.peek() << endl;
    cout << "Size: " << s.getSize() << endl;

    s.pop();
    

 

    cout << "Empty? " << (s.isEmpty() ? "Yes" : "No") << endl;

    Stack<string> names;

    names.push("Ali");
    names.push("Sara");
   

    return 0;
}
