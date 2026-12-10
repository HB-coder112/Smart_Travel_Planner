#include <iostream>
#include "../src/Structures.cpp"
using namespace std;

int main() {
    Stack<int> s;

    s.push(10);
    s.push(20);
    s.push(30);

    s.display();

    cout << "Top element: " << s.peek() << endl;
    cout << "Size: " << s.size() << endl;

    s.pop();
    s.display();

    s.clear();

    cout << "Empty? " << (s.isEmpty() ? "Yes" : "No") << endl;

    Stack<string> names;

    names.push("Ali");
    names.push("Sara");
    names.display();

    return 0;
}
