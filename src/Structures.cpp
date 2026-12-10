#include <iostream>
using namespace std;

template <typename T>
class LinkedList
{
    struct Node
    {
        T data;
        Node *next;
        Node(T x) : data(x), next(nullptr) {}
    };
    Node *head, *tail;
    unsigned int size;

public:
    LinkedList() : head(nullptr), tail(nullptr), size(0) {}
    ~LinkedList()
    {
        if (!head)
            return;
        while (head)
        {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
    }

    void Insert(T data)
    {
        Node *node = new Node(data);
        if (!head)
            head = tail = node;
        else
        {
            tail->next = node;
            tail = node;
        }
        size++;
    }
    void Delete(T key)
    {
        Node *previous = nullptr;
        Node *cur = head;
        if (!head)
            { cout<<"Nothing here Empty!"<<endl;return;}
        while (cur)
        {

            if (cur->data == key)
            {
                if (!previous)
                    head = head->next;
                else

                    previous->next = cur->next;

                if (cur == tail)
                    tail = previous;

                delete cur;
                size--;
                cout<<"Deleted successfully"<<endl;
                return;
            }

            previous = cur;
            cur = cur->next;
        }
        cout<<"Not found"<<endl;
    }

    bool Search(T key) const{
        if(!head) {cout<<"Nothing here Empty!"<<endl;return false;}
        Node* cur = head;
        while(cur){
           if(cur->data == key)
           return true;
           cur = cur->next;
        }
        return false;
    }
    void Display() const
    {
        if (!head)
        {
            cout << "Nothing here. Empty!" << endl;
            return;
        }
        Node *cur = head;
        cout << "Displaying records" << endl;
        while (cur)
        {
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout<<endl;
    }
    bool isEmpty() const{
        return size==0;
    }
    unsigned int getSize() const{
        return size;
    }
};
