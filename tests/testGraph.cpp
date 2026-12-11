#include <iostream>
#include "../src/Structures.cpp"
using namespace std;
int main(){
    Location l1(1,"lahore","Punjab" , 1);
    Location l2(2,"karachi","Sindh" , 0);
    Location l3(3,"multan","Punjab" , 1);
    Location l4(4,"abc","Punjab" , 0);
    Location l5(5,"xyz","Punjab" , 1);

    Graph g1;
   g1.addLocation(l1);
   g1.addLocation(l2);
   g1.addLocation(l3);
   g1.addLocation(l4);
   g1.addLocation(l5);
   g1.displayLocations();
}