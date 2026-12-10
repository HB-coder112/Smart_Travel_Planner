#include <iostream>
#include "../src/Structures.cpp"

int main(){
    LinkedList<int> num;
    num.Insert(2);
    num.Insert(3);
    num.Insert(4);
    num.Insert(5);
    num.Insert(3);
    num.Insert(6);
    num.Insert(9);
    num.Display();
   cout<< (num.Search(-00)?"found":"Not found")<<endl;
cout<<num.getSize();
cout<<endl;
cout <<"The list is "<<(num.isEmpty()?" ":"not ") <<"empty"<<endl;
    // num.Delete(4);
    // num.Display();
    // num.Delete(2);
    // num.Display();
    // num.Delete(3);
    // num.Display();
    // num.Delete(6);
    // num.Display();
    // num.Delete(9);
    // num.Delete(5);
    // num.Display();
    // num.Delete(3);
    // num.Delete(2);

}
