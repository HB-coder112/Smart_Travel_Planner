#include <iostream>
#include <stdexcept>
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
        {
            cout << "Nothing here Empty!" << endl;
            return;
        }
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
                cout << "Deleted successfully" << endl;
                return;
            }

            previous = cur;
            cur = cur->next;
        }
        cout << "Not found" << endl;
    }

    T *Search(T key)
    {
        Node *cur = head;

        while (cur)
        {
            if (cur->data == key)
                return &cur->data;

            cur = cur->next;
        }

        return nullptr;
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
        cout << endl;
    }
    bool isEmpty() const
    {
        return size == 0;
    }
    unsigned int getSize() const
    {
        return size;
    }
};

template <class T>
class Stack
{
private:
    struct Node
    {
        T data;
        Node *next;

        Node(T val) : data(val), next(NULL) {}
    };
    Node *topNode;
    int count;

public:
    Stack() : topNode(NULL), count(0) {}

    ~Stack()
    {
        clear();
    }

    bool isEmpty() const
    {
        return topNode == NULL;
    }

    int size() const
    {
        return count;
    }

    void push(T value)
    {
        Node *newNode = new Node(value);
        newNode->next = topNode;
        topNode = newNode;
        count++;
    }

    void pop()
    {
        if (isEmpty())
        {
            cout << "Stack Underflow: nothing to pop." << endl;
            return;
        }
        Node *temp = topNode;
        topNode = topNode->next;
        delete temp;
        count--;
    }

    T peek() const
    {
        if (isEmpty())
        {
            cout << "Stack is empty." << endl;
            return T();
        }
        return topNode->data;
    }

    void display() const
    {
        if (isEmpty())
        {
            cout << "Stack is empty." << endl;
            return;
        }

        Node *curr = topNode;

        cout << "Top -> ";
        while (curr != NULL)
        {
            cout << curr->data << " ";
            curr = curr->next;
        }
        cout << "<- Bottom" << endl;
    }

    void clear()
    {
        while (!isEmpty())
        {
            pop();
        }
    }
};

template <typename T>
class BST
{

    struct Node
    {
        T data;
        Node *left;
        Node *right;
        Node(T x) : data(x), left(nullptr), right(nullptr) {}
    };

    Node *root;
    unsigned int size;

    void clear(Node *node)
    {
        if (!node)
            return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    Node *insert(Node *node, T val)
    {
        if (!node)
        {
            size++;
            return new Node(val);
        }
        if (val < node->data)
            node->left = insert(node->left, val);
        else if (val > node->data)
            node->right = insert(node->right, val);

        return node;
    }

    Node *findMin(Node *node) const
    {
        if (!node || !node->left)
            return node;

        return findMin(node->left);
    }

    Node *findMax(Node *node) const
    {
        if (!node || !node->right)
            return node;

        return findMax(node->right);
    }

    Node *remove(Node *node, T key, bool &found)
    {
        if (!node)
            return nullptr;

        if (key < node->data)
            node->left = remove(node->left, key, found);
        else if (key > node->data)
            node->right = remove(node->right, key, found);
        else
        {
            found = true;
            if (!node->left && !node->right)
            {
                delete node;
                size--;
                return nullptr;
            }
            if (!node->left)
            {
                Node *temp = node->right;
                delete node;
                size--;
                return temp;
            }
            if (!node->right)
            {
                Node *temp = node->left;
                delete node;
                size--;
                return temp;
            }

            Node *succ = findMin(node->right);
            node->data = succ->data;
            bool ignored = false;
            node->right = remove(node->right, succ->data, ignored);
        }
        return node;
    }

    bool search(Node *node, T key) const
    {
        if (!node)
            return false;

        if (key == node->data)
            return true;

        return (key < node->data) ? search(node->left, key) : search(node->right, key);
    }

    void inorder(Node *node) const
    {
        if (!node)
            return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node *node) const
    {
        if (!node)
            return;

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node *node) const
    {
        if (!node)
            return;

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

public:
    BST() : root(nullptr), size(0) {}

    ~BST()
    {
        clear(root);
        root = nullptr;
        size = 0;
    }

    void Insert(T val)
    {
        root = insert(root, val);
    }

    void Delete(T key)
    {
        if (!root)
        {
            cout << "Empty!" << endl;
            return;
        }
        bool found = false;
        root = remove(root, key, found);
        cout << (found ? "Deleted successfully" : "Not found") << endl;
    }

    bool Search(T key) const
    {
        if (!root)
        {
            cout << "Empty!" << endl;
            return false;
        }
        return search(root, key);
    }

    T FindMin() const
    {
        if (!root)
        {
            throw out_of_range("Tree is empty");
        }

        return findMin(root)->data;
    }

    T FindMax() const
    {
        if (!root)
        {
            throw out_of_range("Tree is empty");
        }
        return findMax(root)->data;
    }

    void Inorder() const
    {
        if (!root)
        {
            cout << "Empty!" << endl;
            return;
        }
        inorder(root);
        cout << endl;
    }

    void Preorder() const
    {
        if (!root)
        {
            cout << "Empty!" << endl;
            return;
        }
        preorder(root);
        cout << endl;
    }

    void Postorder() const
    {
        if (!root)
        {
            cout << "Nothing here. Empty!" << endl;
            return;
        }
        postorder(root);
        cout << endl;
    }

    bool isEmpty() const { return size == 0; }
    unsigned int getSize() const { return size; }
};

template <class T>
class Queue
{
private:
    struct Node
    {
        T data;
        Node *next;
    };
    Node *front;
    Node *rear;
    unsigned int size;

public:
    Queue()
    {
        front = nullptr;
        rear = nullptr;
        size = 0;
    }

    bool isEmpty()
    {
        if (front == nullptr)
            return true;

        return false;
    }

    void enqueue(T value)
    {
        Node *newNode = new Node;

        newNode->data = value;
        newNode->next = nullptr;

        if (isEmpty())
        {
            front = newNode;
            rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    void dequeue()
    {
        if (isEmpty())
        {
            throw underflow_error("queue is empty");
        }
        else
        {
            Node *temp = front;
            cout << temp->data << " deleted" << endl;
            front = front->next;
            if (front == NULL)
            {
                rear = NULL;
            }

            delete temp;
            size--;
        }
    }

    void peek()
    {
        if (isEmpty())
        {
            cout << "\n Queue is Empty" << endl;
        }
        else
        {
            cout << "Front Element: "
                 << front->data << endl;
        }
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "\n Queue is Empty";
        }
        else
        {
            Node *temp = front;

            while (temp != nullptr)
            {
                cout << temp->data << " ";
                temp = temp->next;
            }
        }
        cout << endl;
    }

    unsigned int getsize()
    {
        return size;
    }
};
class Edge
{
public:
    int destination_id;
    double distance;
    double traveltime;
    double travelcost;
    Edge(int id, double dist, double time, double cost)
        : destination_id(id), distance(dist),
          traveltime(time), travelcost(cost) {}
    friend ostream &operator<<(ostream &out, const Edge &edge)
    {
        out << "Destination: " << edge.destination_id
            << " | Distance: " << edge.distance
            << " | Time: " << edge.traveltime
            << " | Cost: " << edge.travelcost;

        return out;
    }
};
class Location
{
public:
    int id;
    string name;
    string region;
    bool active;
    LinkedList<Edge> adjacencyList;
    Location(int ID, string Name, string Region, bool Active)
    {
        id = ID;
        name = Name;
        region = Region;
        active = Active;
    }
    friend ostream &operator<<(ostream &out, const Location &loc)
    {
        out << loc.id << " " << loc.name << " " << loc.region << " " << (loc.active ? " Yes " : " No ") << endl;
        return out;
    }
    bool operator==(const Location &other) const
    {
        return id == other.id;
    }
};
class Graph
{

    LinkedList<Location> locations;
    BST<int> locationIndexes;

public:
    Graph()
    {
    }
    void addLocation(Location data)
    {

        if (locationIndexes.Search(data.id))
        {
            cout << "Location ID already exists!" << endl;
            return;
        }

        locations.Insert(data);
        locationIndexes.Insert(data.id);
    }
    Location *findLocation(int id)
    {
        //   locations.Search();
    }
    void updateLocation()
    {
    }
    void displayLocations()
    {
        locations.Display();
        locationIndexes.Inorder();
    }
    void addRoute(int sourceID, int destID,
                  double distance, double time, double cost)
    {

        Location *source = findLocation(sourceID);
        Location *destination = findLocation(destID);

        if (source == nullptr || destination == nullptr)
        {
            cout << "Location not found!" << endl;
            return;
        }

        if (sourceID == destID)
        {
            cout << "A location cannot connect to itself!" << endl;
            return;
        }

        Edge forward(destID, distance, time, cost);
        Edge backward(sourceID, distance, time, cost);

        source->adjacencyList.Insert(forward);
        destination->adjacencyList.Insert(backward);
    }
};