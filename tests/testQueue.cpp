#include <iostream>
#include "../src/Structures.cpp"
using namespace std;
int main()
{
    try
    {

        Queue<string> q;
        // q.dequeue();
        cout << q.getSize()<< endl;
        q.enqueue("hamid");
        q.enqueue("ali");
        q.enqueue("mudassir");
        q.enqueue("danish");
        q.enqueue("abdullah");
        q.enqueue("faisal");
        q.enqueue("abc");
        q.enqueue("xyz");
        cout << q.getSize() << endl;

        q.dequeue();
        q.dequeue();
        q.dequeue();
        q.dequeue();
        q.dequeue();
        q.dequeue();
    }  
    catch (exception &e)
    {
        cout << e.what();
    }
}
