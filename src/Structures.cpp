#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <cctype>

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
    Node *head;
    Node *tail;
    unsigned int size;

public:
    LinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~LinkedList()
    {
        Node *cur = head;
        while (cur)
        {
            Node *temp = cur;
            cur = cur->next;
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

    void insertAtHead(T data)
    {
        Node *node = new Node(data);
        if (!head)
            head = tail = node;
        else
        {
            node->next = head;
            head = node;
        }
        size++;
    }

    bool Delete(T key)
    {
        Node *prev = nullptr;
        Node *cur = head;
        while (cur)
        {
            if (cur->data == key)
            {
                if (!prev)
                    head = cur->next;
                else
                    prev->next = cur->next;

                if (cur == tail)
                    tail = prev;

                delete cur;
                size--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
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

    T *getHeadData() const
    {
        if (head)
            return &head->data;

        return nullptr;
    }

    Node *getHead() const
    {
        return head;
    }

    T removeHead()
    {
        if (!head)
            throw out_of_range("List is empty");

        Node *temp = head;
        T data = temp->data;
        head = head->next;
        if (!head)
            tail = nullptr;

        delete temp;
        size--;
        return data;
    }

    void Display() const
    {
        Node *cur = head;
        if (!cur)
        {
            cout << "Nothing here. Empty!\n";
            return;
        }
        while (cur)
        {
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout << "\n";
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

template <typename T>
class Stack
{
private:
    LinkedList<T> list;

public:
    void push(T value)
    {
        list.insertAtHead(value);
    }

    T pop()
    {
        return list.removeHead();
    }

    T peek()
    {
        T *val = list.getHeadData();
        if (!val)
            throw out_of_range("Stack is empty");

        return *val;
    }

    bool isEmpty() const
    {
        return list.isEmpty();
    }

    unsigned int getSize() const
    {
        return list.getSize();
    }
};

template <typename T>
class Queue
{
private:
    LinkedList<T> list;

public:
    void enqueue(T value)
    {
        list.Insert(value);
    }

    T dequeue()
    {
        return list.removeHead();
    }

    T peek()
    {
        T *val = list.getHeadData();
        if (!val)
            throw out_of_range("Queue is empty");

        return *val;
    }

    bool isEmpty() const
    {
        return list.isEmpty();
    }

    unsigned int getSize() const
    {
        return list.getSize();
    }
};

template <typename T>
class BST
{
    struct Node
    {
        T data;
        Node *left, *right;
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

public:
    BST() : root(nullptr), size(0) {}

    ~BST()
    {
        clear(root);
    }

    void Insert(T val)
    {
        root = insert(root, val);
    }

    void Delete(T key)
    {
        bool found = false;
        root = remove(root, key, found);
    }

    bool Search(T key) const
    {
        return search(root, key);
    }

    T FindMin() const
    {
        if (!root)
            throw out_of_range("Tree is empty");

        return findMin(root)->data;
    }

    T FindMax() const
    {
        if (!root)
            throw out_of_range("Tree is empty");

        return findMax(root)->data;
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

    void Inorder() const
    {
        if (!root)
        {
            cout << "Empty!\n";
            return;
        }
        inorder(root);
        cout << "\n";
    }

    void Preorder() const
    {
        if (!root)
        {
            cout << "Empty!\n";
            return;
        }
        preorder(root);
        cout << "\n";
    }

    void Postorder() const
    {
        if (!root)
        {
            cout << "Empty!\n";
            return;
        }
        postorder(root);
        cout << "\n";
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

class Edge
{
public:
    int destinationID;
    double distance;
    double travelTime;
    double travelCost;

    Edge(int destID = 0, double dist = 0, double time = 0, double cost = 0)
        : destinationID(destID), distance(dist), travelTime(time), travelCost(cost) {}

    bool operator==(const Edge &other) const
    {
        return destinationID == other.destinationID;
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

    Location() : id(0), active(true) {}
    Location(int ID, string Name, string Region, bool Active = true)
        : id(ID), name(Name), region(Region), active(Active) {}

    bool operator==(const Location &other) const
    {
        return id == other.id;
    }
};

class Graph
{
private:
    LinkedList<Location> locations;
    BST<int> locationIndexes;

public:
    void addLocation(const Location &loc, bool message = true)
    {
        if (locationIndexes.Search(loc.id))
        {
            cout << "Location ID already exists!\n";
            return;
        }
        if (findLocationByName(loc.name))
        {
            cout << "Location name already exists!\n";
            return;
        }
        locations.Insert(loc);
        locationIndexes.Insert(loc.id);
        if (message)
            cout << "Location added successfully" << endl;
    }

    void updateLocation(int id, const string &name, const string &region, bool active)
    {
        Location *sameName = findLocationByName(name);
        if (sameName && sameName->id != id)
        {
            cout << "Location name already exists!\n";
            return;
        }
        auto node = locations.getHead();
        while (node)
        {
            if (node->data.id == id)
            {
                node->data.name = name;
                node->data.region = region;
                node->data.active = active;
                cout << "Location updated successfully.\n";
                return;
            }
            node = node->next;
        }
        cout << "Location not found.\n";
    }

    void removeLocation(int id)
    {
        if (!locationIndexes.Search(id))
        {
            cout << "Location not found.\n";
            return;
        }
        auto node = locations.getHead();
        while (node)
        {
            if (node->data.id != id)
            {
                node->data.adjacencyList.Delete(Edge(id, 0, 0, 0));
            }
            node = node->next;
        }
        locations.Delete(Location(id, "", "", false));
        locationIndexes.Delete(id);
        cout << "Location removed successfully.\n";
    }

    Location *findLocationById(int id) const
    {
        auto node = locations.getHead();
        while (node)
        {
            if (node->data.id == id && node->data.active)
                return &node->data;

            node = node->next;
        }
        return nullptr;
    }

    static string toLower(string text)
    {
        for (char &c : text)
            c = tolower(static_cast<unsigned char>(c));
        return text;
    }

    Location *findLocationByName(const string &name) const
    {
        auto node = locations.getHead();
        while (node)
        {
            if (toLower(node->data.name) == toLower(name) && node->data.active)
                return &node->data;

            node = node->next;
        }
        return nullptr;
    }

    void addRoute(int sourceID, int destID, double distance, double time, double cost, bool msg = true)
    {
        Location *source = findLocationById(sourceID);
        Location *destination = findLocationById(destID);

        if (!source || !destination)
        {
            cout << "Location not found!\n";
            return;
        }
        if (distance < 0 || time < 0 || cost < 0)
        {
            cout << "Distance, time, and cost cannot be negative!\n";
            return;
        }
        if (!source->active || !destination->active)
        {
            cout << "One or both locations are inactive.\n";
            return;
        }
        if (sourceID == destID)
        {
            cout << "A location cannot connect to itself!\n";
            return;
        }
        auto edgeNode = source->adjacencyList.getHead();
        while (edgeNode)
        {
            if (edgeNode->data.destinationID == destID)
            {
                cout << "Route already exists. Use update instead.\n";
                return;
            }
            edgeNode = edgeNode->next;
        }
        source->adjacencyList.Insert(Edge(destID, distance, time, cost));
        destination->adjacencyList.Insert(Edge(sourceID, distance, time, cost));
        if (msg)
            cout << "Route added successfully.\n";
    }

    void updateRoute(int src, int dst, double dist, double time, double cost)
    {
        if (dist < 0 || time < 0 || cost < 0)
        {
            cout << "Distance, time, and cost cannot be negative.\n";
            return;
        }
        Location *source = findLocationById(src);
        Location *destination = findLocationById(dst);
        if (!source || !destination || !source->active || !destination->active || src == dst)
        {
            cout << "Invalid source or destination.\n";
            return;
        }
        if (!source->adjacencyList.Search(Edge(dst, 0, 0, 0)))
        {
            cout << "Route does not exist. Use add instead.\n";
            return;
        }
        source->adjacencyList.Delete(Edge(dst, 0, 0, 0));
        destination->adjacencyList.Delete(Edge(src, 0, 0, 0));
        source->adjacencyList.Insert(Edge(dst, dist, time, cost));
        destination->adjacencyList.Insert(Edge(src, dist, time, cost));
        cout << "Route updated successfully.\n";
    }

    void removeRoute(int sourceID, int destID)
    {
        Location *source = findLocationById(sourceID);
        Location *destination = findLocationById(destID);
        if (source)
            source->adjacencyList.Delete(Edge(destID, 0, 0, 0));
        if (destination)
            destination->adjacencyList.Delete(Edge(sourceID, 0, 0, 0));

        cout << "Route removed (if it existed).\n";
    }

    void displayLocations() const
    {
        auto node = locations.getHead();
        bool found = false;
        while (node)
        {
            if (node->data.active)
            {
                cout << "ID: " << node->data.id << " | Name: " << node->data.name
                     << " | Region: " << node->data.region << "\n";
                found = true;
            }
            node = node->next;
        }
        if (!found)
            cout << "No locations available.\n";
    }

    void displayRoutes() const
    {
        auto node = locations.getHead();
        bool found = false;
        while (node)
        {
            if (node->data.active)
            {
                auto edgeNode = node->data.adjacencyList.getHead();
                while (edgeNode)
                {
                    Location *dest = findLocationById(edgeNode->data.destinationID);
                    if (dest && dest->active)
                    {
                        cout << node->data.name << " -> " << dest->name
                             << " | Dist: " << edgeNode->data.distance
                             << " | Time: " << edgeNode->data.travelTime
                             << " | Cost: " << edgeNode->data.travelCost << "\n";
                        found = true;
                    }
                    edgeNode = edgeNode->next;
                }
            }
            node = node->next;
        }
        if (!found)
            cout << "No routes available.\n";
    }

    // ---- Read-only helpers used by TravelTUI.cpp ----

    // All active locations, in the order they were added.
    vector<const Location *> listLocations() const
    {
        vector<const Location *> result;
        auto node = locations.getHead();
        while (node)
        {
            if (node->data.active)
                result.push_back(&node->data);

            node = node->next;
        }
        return result;
    }

    // Routes leaving a location that lead to an active location.
    vector<Edge> routesOf(const Location &loc) const
    {
        vector<Edge> result;
        auto edgeNode = loc.adjacencyList.getHead();
        while (edgeNode)
        {
            if (findLocationById(edgeNode->data.destinationID))
                result.push_back(edgeNode->data);

            edgeNode = edgeNode->next;
        }
        return result;
    }

    // Number of two-way routes, counting each one once.
    int routeCount() const
    {
        int count = 0;
        for (const Location *loc : listLocations())
            for (const Edge &edge : routesOf(*loc))
                if (loc->id < edge.destinationID)
                    count++;

        return count;
    }

    // True if a direct route joins the two locations.
    bool findRoute(int sourceID, int destID) const
    {
        Location *source = findLocationById(sourceID);
        if (!source)
            return false;

        for (const Edge &edge : routesOf(*source))
            if (edge.destinationID == destID)
                return true;

        return false;
    }

    int getMaxID() const
    {
        int maxId = 0;
        auto node = locations.getHead();
        while (node)
        {
            if (node->data.id > maxId)
                maxId = node->data.id;

            node = node->next;
        }
        return maxId;
    }

    vector<int> BFS(int startID)
    {
        vector<int> result;
        Location *start = findLocationById(startID);
        if (!start || !start->active || startID < 0)
            return result;

        int bound = max(startID, getMaxID());
        Queue<int> q;
        vector<bool> visited(bound + 1, false);
        q.enqueue(startID);
        visited[startID] = true;

        while (!q.isEmpty())
        {
            int curr = q.dequeue();
            result.push_back(curr);

            Location *loc = findLocationById(curr);
            if (!loc || !loc->active)
                continue;

            auto edgeNode = loc->adjacencyList.getHead();
            while (edgeNode)
            {
                int nextID = edgeNode->data.destinationID;
                Location *nextLoc = findLocationById(nextID);
                if (nextLoc && nextLoc->active && nextID >= 0 && nextID <= bound && !visited[nextID])
                {
                    visited[nextID] = true;
                    q.enqueue(nextID);
                }
                edgeNode = edgeNode->next;
            }
        }
        return result;
    }

    vector<int> DFS(int startID)
    {
        vector<int> result;
        Location *start = findLocationById(startID);
        if (!start || !start->active || startID < 0)
            return result;

        int bound = max(startID, getMaxID());
        Stack<int> s;
        vector<bool> visited(bound + 1, false);

        s.push(startID);

        while (!s.isEmpty())
        {
            int curr = s.pop();
            if (visited[curr])
                continue;
            visited[curr] = true;
            result.push_back(curr);

            Location *loc = findLocationById(curr);
            if (!loc || !loc->active)
                continue;

            auto edgeNode = loc->adjacencyList.getHead();
            while (edgeNode)
            {
                int nextID = edgeNode->data.destinationID;
                Location *nextLoc = findLocationById(nextID);
                if (nextLoc && nextLoc->active && nextID >= 0 && nextID <= bound && !visited[nextID])
                {
                    s.push(nextID);
                }
                edgeNode = edgeNode->next;
            }
        }
        return result;
    }

    void saveLocationsToFile(ofstream &file) const
    {
        auto node = locations.getHead();
        while (node)
        {
            if (node->data.active)
            {
                file << node->data.id << "," << node->data.name << ","
                     << node->data.region << "," << (node->data.active ? 1 : 0) << "\n";
            }
            node = node->next;
        }
    }

    void saveRoutesToFile(ofstream &file) const
    {
        auto node = locations.getHead();
        while (node)
        {
            if (node->data.active)
            {
                auto edgeNode = node->data.adjacencyList.getHead();
                while (edgeNode)
                {
                    if (node->data.id < edgeNode->data.destinationID)
                    { // Prevent duplicates
                        file << node->data.id << "," << edgeNode->data.destinationID << ","
                             << edgeNode->data.distance << "," << edgeNode->data.travelTime << ","
                             << edgeNode->data.travelCost << "\n";
                    }
                    edgeNode = edgeNode->next;
                }
            }
            node = node->next;
        }
    }
};

struct HeapNode
{
    int locationID;
    double weight;
};

class MinHeap
{
private:
    vector<HeapNode> heap;

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (heap[index].weight < heap[parent].weight)
            {
                swap(heap[index], heap[parent]);
                index = parent;
            }
            else
                break;
        }
    }

    void heapifyDown(int index)
    {
        int size = heap.size();
        while (true)
        {
            int smallest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            if (left < size && heap[left].weight < heap[smallest].weight)
                smallest = left;
            if (right < size && heap[right].weight < heap[smallest].weight)
                smallest = right;
            if (smallest != index)
            {
                swap(heap[index], heap[smallest]);
                index = smallest;
            }
            else
                break;
        }
    }

public:
    void insert(int id, double weight)
    {
        heap.push_back({id, weight});
        heapifyUp(heap.size() - 1);
    }

    HeapNode extractMin()
    {
        if (heap.empty())
            throw out_of_range("Heap is empty");

        HeapNode min = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty())
            heapifyDown(0);

        return min;
    }

    bool isEmpty() const
    {
        return heap.empty();
    }
};

class RouteFinder
{
public:
    struct RouteResult
    {
        bool found;
        int sourceID;
        int destID;
        string preference;
        vector<int> path;
        double totalDistance;
        double totalTime;
        double totalCost;

        RouteResult() : found(false), sourceID(0), destID(0), totalDistance(0), totalTime(0), totalCost(0) {}
    };

    static RouteResult findRoute(Graph &graph, int sourceID, int destID, const string &preference)
    {
        RouteResult result;
        result.sourceID = sourceID;
        result.destID = destID;
        result.preference = preference;

        if (sourceID < 0 || destID < 0)
            return result;

        Location *src = graph.findLocationById(sourceID);
        Location *dst = graph.findLocationById(destID);
        if (!src || !dst || !src->active || !dst->active)
            return result;

        if (sourceID == destID)
        {
            result.found = true;
            result.path.push_back(sourceID);
            return result;
        }

        int bound = max({sourceID, destID, graph.getMaxID()});
        vector<double> dist(bound + 1, 1e18);
        vector<int> prev(bound + 1, -1);
        vector<bool> visited(bound + 1, false);

        dist[sourceID] = 0;
        MinHeap pq;
        pq.insert(sourceID, 0);

        while (!pq.isEmpty())
        {
            HeapNode current = pq.extractMin();
            int u = current.locationID;

            if (u < 0 || u > bound || visited[u])
                continue;
            visited[u] = true;
            if (u == destID)
                break;

            Location *loc = graph.findLocationById(u);
            if (!loc || !loc->active)
                continue;

            auto edgeNode = loc->adjacencyList.getHead();
            while (edgeNode)
            {
                Edge &edge = edgeNode->data;
                int v = edge.destinationID;
                Location *nextLoc = graph.findLocationById(v);
                if (nextLoc && nextLoc->active && v >= 0 && v <= bound &&
                    edge.distance >= 0 && edge.travelTime >= 0 && edge.travelCost >= 0)
                {
                    double weight = 0;
                    if (preference == "Shortest")
                        weight = edge.distance;
                    else if (preference == "Fastest")
                        weight = edge.travelTime;
                    else if (preference == "Cheapest")
                        weight = edge.travelCost;
                    else
                        return result;

                    if (dist[u] + weight < dist[v])
                    {
                        dist[v] = dist[u] + weight;
                        prev[v] = u;
                        pq.insert(v, dist[v]);
                    }
                }
                edgeNode = edgeNode->next;
            }
        }

        if (dist[destID] == 1e18)
            return result;

        result.found = true;
        int curr = destID;
        while (curr != -1)
        {
            result.path.push_back(curr);
            curr = prev[curr];
        }
        reverse(result.path.begin(), result.path.end());

        for (size_t i = 0; i + 1 < result.path.size(); ++i)
        {
            Location *loc = graph.findLocationById(result.path[i]);
            if (!loc)
                continue;
            auto edgeNode = loc->adjacencyList.getHead();
            while (edgeNode)
            {
                if (edgeNode->data.destinationID == result.path[i + 1])
                {
                    result.totalDistance += edgeNode->data.distance;
                    result.totalTime += edgeNode->data.travelTime;
                    result.totalCost += edgeNode->data.travelCost;
                    break;
                }
                edgeNode = edgeNode->next;
            }
        }
        return result;
    }
};

class TravelRecord
{
public:
    int sourceID;
    int destID;
    string preference;
    vector<int> path;
    double totalDistance;
    double totalTime;
    double totalCost;

    TravelRecord() : sourceID(0), destID(0), totalDistance(0), totalTime(0), totalCost(0) {}
    TravelRecord(int src, int dst, string pref, vector<int> p, double dist, double time, double cost)
        : sourceID(src), destID(dst), preference(pref), path(p), totalDistance(dist), totalTime(time), totalCost(cost) {}

    string pathToString() const
    {
        string res = "";
        for (size_t i = 0; i < path.size(); ++i)
        {
            res += to_string(path[i]);
            if (i < path.size() - 1)
                res += "-";
        }
        return res;
    }
};

class FileManager
{
public:
    static void loadLocations(Graph &graph, const string &filename = "data/Locations.csv")
    {
        ifstream file(filename);
        if (!file.is_open())
            return;
        string line;
        getline(file, line);
        while (getline(file, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string idStr, name, region, activeStr;
            if (getline(ss, idStr, ',') && getline(ss, name, ',') && getline(ss, region, ',') && getline(ss, activeStr, ','))
            {
                try
                {
                    int id = stoi(idStr);
                    bool active = (activeStr == "1" || activeStr == "true" || activeStr == " true");
                    graph.addLocation(Location(id, name, region, active), false);
                }
                catch (...)
                {
                }
            }
        }
    }

    static void loadRoutes(Graph &graph, const string &filename = "data/Routes.csv")
    {
        ifstream file(filename);
        if (!file.is_open())
            return;
        string line;
        getline(file, line);
        while (getline(file, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string srcStr, dstStr, distStr, timeStr, costStr;
            if (getline(ss, srcStr, ',') && getline(ss, dstStr, ',') && getline(ss, distStr, ',') && getline(ss, timeStr, ',') && getline(ss, costStr, ','))
            {
                try
                {
                    graph.addRoute(stoi(srcStr), stoi(dstStr), stod(distStr), stod(timeStr), stod(costStr), false);
                }
                catch (...)
                {
                }
            }
        }
    }

    static void saveLocations(const Graph &graph, const string &filename = "data/Locations.csv")
    {
        ofstream file(filename);
        file << "ID,Name,Region,Active\n";
        graph.saveLocationsToFile(file);
    }

    static void saveRoutes(const Graph &graph, const string &filename = "data/Routes.csv")
    {
        ofstream file(filename);
        file << "SourceID,DestinationID,Distance,Time,Cost\n";
        graph.saveRoutesToFile(file);
    }

    static void loadHistory(vector<TravelRecord> &history, const string &filename = "data/History.csv")
    {
        ifstream file(filename);
        if (!file.is_open())
            return;
        string line;
        getline(file, line);
        while (getline(file, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string srcStr, dstStr, pref, pathStr, distStr, timeStr, costStr;
            if (getline(ss, srcStr, ',') && getline(ss, dstStr, ',') && getline(ss, pref, ',') && getline(ss, pathStr, ',') && getline(ss, distStr, ',') && getline(ss, timeStr, ',') && getline(ss, costStr, ','))
            {
                try
                {
                    vector<int> path;
                    if (!pathStr.empty() && pathStr.front() == '"')
                        pathStr = pathStr.substr(1);
                    if (!pathStr.empty() && pathStr.back() == '"')
                        pathStr.pop_back();

                    stringstream pSS(pathStr);
                    string idStr;
                    while (getline(pSS, idStr, '-'))
                        path.push_back(stoi(idStr));

                    history.push_back(TravelRecord(stoi(srcStr), stoi(dstStr), pref, path, stod(distStr), stod(timeStr), stod(costStr)));
                }
                catch (...)
                {
                }
            }
        }
    }

    static void saveHistory(const vector<TravelRecord> &history, const string &filename = "data/History.csv")
    {
        ofstream file(filename);
        file << "SourceID,DestinationID,Preference,Path,Distance,Time,Cost\n";
        for (const auto &rec : history)
        {
            file << rec.sourceID << "," << rec.destID << "," << rec.preference << ",\""
                 << rec.pathToString() << "\"," << rec.totalDistance << ","
                 << rec.totalTime << "," << rec.totalCost << "\n";
        }
    }
};