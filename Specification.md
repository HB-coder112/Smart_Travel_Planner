# Smart Travel Planner
## Master Project Specification

## 1. Project Overview

Smart Travel Planner is a console-based C++ application for managing travel locations and the routes connecting them. Users can add and manage locations, create routes, explore the travel network, and find the shortest, fastest, or cheapest route between two locations.

The project will be developed incrementally. First, the required data structures will be implemented and tested. Then they will be combined to build the travel network, route-finding features, file handling, and complete application.

This document is the master reference for the project's directory structure, classes, functions, dependencies, and application workflow.

---

## 2. Exact Project Directory Structure

The project uses only **two main source files**:

- `src/Structures.cpp`: Contains the implementations of all custom data structures and supporting classes.
- `src/Smart_travel_Planner.cpp`: Contains the application logic, menus, integration of components, and `main()`.

Do not create separate `.h` or `.cpp` files for every class. Keep the project in this structure:

```text
DSA-Final-Project/
│
├── data/
│   ├── Locations.csv
│   ├── Routes.csv
│   └── History.csv
│
├── src/
│   ├── Structures.cpp
│   └── Smart_travel_Planner.cpp
│
├── tests/
│   ├── testLinkedList.cpp
│   ├── testStack.cpp
│   ├── testQueue.cpp
│   ├── testBST.cpp
│   ├── testGraph.cpp
│   ├── testMinHeap.cpp
│   └── testRouteFinder.cpp
│
├── .gitignore
└── README.md
```

### Responsibilities of the two source files

**`Structures.cpp`**

This file contains the data structure and supporting class definitions and implementations, in the development order described in this document:

1. LinkedList
2. Stack
3. Queue
4. BST
5. Location
6. Edge
7. Graph
8. MinHeap
9. RouteFinder
10. TravelRecord
11. FileManager

Keep the complete template definitions in this file because other source files include it directly.

**`Smart_travel_Planner.cpp`**

This file contains:

- `#include "Structures.cpp"`
- Application-level `TravelPlanner` class.
- Main menu and submenus.
- User input and output.
- Integration of Graph, RouteFinder, FileManager, and TravelRecord.
- `main()` function.

The application file uses the classes defined in `Structures.cpp`. Do not duplicate their implementations in the planner file.

**Test files**

Each test file includes the same `Structures.cpp` file using the relative path:

```cpp
#include "../src/Structures.cpp"
```

For example, `tests/testLinkedList.cpp` tests LinkedList. It has its own test `main()`. Compile each test separately from the project root. Do not compile test files together with the application.

### Important compilation rule

Because `Smart_travel_Planner.cpp` includes `Structures.cpp`, compile only the planner source file for the application. Do not also pass `Structures.cpp` as a separate compiler input, or the same definitions may be compiled twice.

Application build command from the project root:

```powershell
g++ -std=c++17 -Wall -Wextra src/Smart_travel_Planner.cpp -o SmartTravelPlanner.exe
```

Run:

```powershell
.\SmartTravelPlanner.exe
```

Example LinkedList test build command from the project root:

```powershell
g++ -std=c++17 -Wall -Wextra tests/testLinkedList.cpp -o testLinkedList.exe
```

Run:

```powershell
.\testLinkedList.exe
```

Use the same approach for the other individual test files.

This arrangement intentionally uses a `.cpp` file as an included implementation file to keep the project to the two main source files you selected. It is not the usual layout for a large C++ application, but it is suitable for this project's chosen structure as long as each executable is compiled from only one source file that includes `Structures.cpp`.

---

## 3. Development Order and Component Requirements

Implement the components in this order. The order starts with the foundational data structures and moves toward the complete application. Each later component should reuse the earlier components where appropriate.

## Stage 1: LinkedList

**Location:** `src/Structures.cpp`

Implement a generic singly linked list from scratch. It will be the underlying structure for Stack and Queue.

The list should maintain:
- A Node containing the stored data and a pointer to the next node.
- A pointer to the first node (`head`).
- A pointer to the last node (`tail`).
- The current number of elements.

Required functions:
- `Insert()`: Insert an element into the list.
- `Delete()`: Find and remove an element.
- `Search()`: Search for an element or matching value.
- `Display()`: Traverse and display the elements.
- `isEmpty()`: Check whether the list contains elements.
- `getSize()`: Return the number of elements.
- Destructor: Release all dynamically allocated nodes.

Handle empty lists, single-element lists, deletion of the first and last elements, and attempts to delete values that do not exist.

**Used later by:** Stack and Queue.

## Stage 2: Stack

**Location:** `src/Structures.cpp`

Implement a generic Stack using the completed LinkedList. Do not create another linked-list implementation inside Stack.

A Stack follows Last In, First Out (LIFO).

Required functions:
- `push()`: Add an element to the top.
- `pop()`: Remove and return the top element.
- `peek()`: Return the top element without removing it.
- `isEmpty()`: Check whether the Stack is empty.
- `getSize()`: Return the number of elements.

**Used later by:** DFS traversal in Graph.

## Stage 3: Queue

**Location:** `src/Structures.cpp`

Implement a generic Queue using the same completed LinkedList.

A Queue follows First In, First Out (FIFO).

Required functions:
- `enqueue()`: Add an element to the rear.
- `dequeue()`: Remove and return the front element.
- `peek()`: Return the front element without removing it.
- `isEmpty()`: Check whether the Queue is empty.
- `getSize()`: Return the number of elements.

**Used later by:** BFS traversal in Graph.

## Stage 4: Binary Search Tree (BST)

**Location:** `src/Structures.cpp`

Implement a Binary Search Tree for storing unique location IDs.

Required functions:
- `insert()`: Insert a location ID.
- `search()`: Search for a location ID.
- `remove()`: Delete an ID while preserving BST properties.
- `findMinimum()`: Return the smallest ID.
- `findMaximum()`: Return the largest ID.
- `inorder()`: Traverse IDs in ascending order.
- `preorder()`: Perform preorder traversal.
- `postorder()`: Perform postorder traversal.
- `isEmpty()`: Check whether the tree is empty.
- `clear()`: Delete all nodes and release memory.
- Destructor: Release dynamically allocated tree nodes.

The BST is an index for finding locations by ID. Graph remains responsible for storing the actual Location objects.

**Used later by:** Graph.

## Stage 5: Location and Edge

**Location:** `src/Structures.cpp`

These classes represent the information stored in the travel network.

### Location

A Location represents a city or destination.

Attributes:
- `id`: Unique integer ID.
- `name`: Location name.
- `region`: Province or region.
- `active`: Whether the location is available for route searches.

Provide the constructor and any simple accessors or validation functions needed by Graph and the application.

### Edge

An Edge represents a direct connection from one location to another.

Attributes:
- `destinationID`: ID of the connected location.
- `distance`: Distance in kilometres.
- `travelTime`: Estimated travel time.
- `travelCost`: Estimated travel cost.
- `next`: Pointer to the next Edge in the adjacency list if using a manually linked adjacency list.

Each route has three values: distance, travel time, and cost. These will be used as alternative weights by Dijkstra's algorithm.

## Stage 6: Graph

**Location:** `src/Structures.cpp`

Implement the travel network as a graph using an adjacency list.

Graph manages:
- The collection of Location objects.
- The adjacency list of route connections.
- The BST used to find a location by ID.

Graph is the source of truth for locations and route connections. The BST is an index and must stay synchronized with the locations managed by Graph.

### Location management functions

- `addLocation()`: Add a new location and register its ID in the BST.
- `updateLocation()`: Update an existing location.
- `removeLocation()`: Remove or deactivate a location and remove its connected routes.
- `findLocationById()`: Find a location using its ID and the BST index.
- `findLocationByName()`: Find a location by name.
- `displayLocations()`: Display available locations.

### Route management functions

- `addRoute()`: Add a connection between two existing locations.
- `updateRoute()`: Update distance, time, or cost for an existing connection.
- `removeRoute()`: Remove a connection.
- `displayRoutes()`: Display route connections and their values.
- `getNeighbours()`: Retrieve locations directly connected to a given location.

Routes are bidirectional. Adding a route from A to B must also create the corresponding connection from B to A. Updating or removing a route must keep both directions consistent.

### Graph traversal functions

- `BFS()`: Traverse reachable locations using the custom Queue.
- `DFS()`: Traverse reachable locations using the custom Stack.
- `isConnected()`: Optionally check whether all active locations belong to one connected network.

BFS and DFS must track visited locations so that a location is not processed repeatedly.

**Uses previously developed:** LinkedList, Stack, Queue, BST, Location, and Edge.

## Stage 7: MinHeap

**Location:** `src/Structures.cpp`

Implement a binary MinHeap using an array-based representation.

A `vector` may be used as the storage array if permitted by the project's rules, but the heap operations must be implemented manually. Do not use `priority_queue`.

Each heap entry should contain the information required by Dijkstra's algorithm, such as a location ID and its current tentative weight.

Required functions:
- `insert()`: Add an entry to the heap.
- `extractMin()`: Remove and return the entry with the smallest key.
- `peekMin()`: Return the smallest entry without removing it.
- `heapifyUp()`: Restore the heap property after insertion.
- `heapifyDown()`: Restore the heap property after removal.
- `swap()`: Exchange two entries.
- `isEmpty()`: Check whether the heap is empty.
- `getSize()`: Return the number of entries.

**Used later by:** RouteFinder.

## Stage 8: RouteFinder and Dijkstra's Algorithm

**Location:** `src/Structures.cpp`

RouteFinder calculates an optimal route between a source location and a destination location. It reads route connections from Graph and uses MinHeap to select the next location with the smallest tentative weight.

The application supports three preferences:

| Preference | Weight used by Dijkstra |
|---|---|
| Shortest | Distance |
| Fastest | Estimated travel time |
| Cheapest | Estimated travel cost |

Required functions:
- `findRoute()`: Run Dijkstra's algorithm for the selected preference.
- `getWeight()`: Get the appropriate weight from an Edge.
- `reconstructPath()`: Rebuild the ordered route using predecessor information.
- `calculatePathTotals()`: Calculate total distance, travel time, and cost for the selected path.
- `displayResult()`: Display the route and its results.

The result should contain:
- Whether a route was found.
- Source and destination.
- Ordered location IDs or Location objects in the path.
- Total distance.
- Estimated travel time.
- Estimated travel cost.
- Selected preference and its optimized total.

Use separate tracking for tentative weights and predecessor information during a search. Dijkstra requires non-negative edge weights, so route distance, time, and cost must not be negative.

Handle missing locations, identical source and destination, unreachable destinations, graphs without routes, and multiple possible paths.

The same Dijkstra implementation supports all three preferences by changing which Edge value is used as the weight.

**Uses previously developed:** Graph and MinHeap.

## Stage 9: TravelRecord

**Location:** `src/Structures.cpp`

TravelRecord represents a route search result that the application chooses to retain in history.

A record can contain:
- Source location ID.
- Destination location ID.
- Selected preference.
- Ordered path of location IDs.
- Total distance.
- Estimated travel time.
- Estimated cost.

Provide the constructor and the accessors or display function needed by TravelPlanner and FileManager. Do not put route-finding logic in this class.

Decide consistently whether every successful search is recorded or only routes explicitly saved by the user.

**Used later by:** FileManager and TravelPlanner.

## Stage 10: FileManager and CSV Storage

**Location:** `src/Structures.cpp`

FileManager handles reading and writing persistent application data. It should not implement graph operations or route-finding algorithms.

Required functions:
- `loadLocations()`: Read location records and add valid locations to Graph.
- `loadRoutes()`: Read route records and add valid connections to Graph.
- `saveLocations()`: Write locations to the CSV file.
- `saveRoutes()`: Write routes to the CSV file.
- `loadHistory()`: Read saved travel records.
- `saveHistory()`: Write travel records.
- `saveAll()`: Save all application data.
- `parseCsvLine()`: Separate a CSV row into fields.
- `validateNumber()`: Check whether a field contains a valid numeric value.

Load locations before routes. A route can only be loaded after both endpoint locations exist.

### Locations.csv

```csv
ID,Name,Region,Active
1,Lahore,Punjab,1
2,Islamabad,Capital,1
3,Multan,Punjab,1
```

### Routes.csv

```csv
SourceID,DestinationID,Distance,Time,Cost
1,2,375,5,3000
1,3,340,4,2000
```

### History.csv

```csv
SourceID,DestinationID,Preference,Path,Distance,Time,Cost
1,2,Shortest,"1-2",375,5,3000
```

The path in History.csv is an ordered sequence of location IDs. Invalid CSV rows should be skipped or reported without crashing the entire application. Missing files should be handled predictably, for example by starting with empty data and creating the files when saving.

## Stage 11: TravelPlanner and Main Application

**Location:** `src/Smart_travel_Planner.cpp`

TravelPlanner coordinates the completed components and provides the console interface. It should not reimplement the data structures or algorithms.

TravelPlanner owns or coordinates:
- Graph.
- RouteFinder.
- FileManager.
- Travel history collection.

Required functions:
- `initialize()`: Load existing locations, routes, and history.
- `run()`: Keep the application running until the user exits.
- `displayMainMenu()`: Display the main options.
- `readMenuChoice()`: Read and validate menu input.
- `locationMenu()`: Handle location operations.
- `routeMenu()`: Handle route operations.
- `searchLocation()`: Search by ID or name.
- `routeSearchMenu()`: Collect source, destination, and route preference.
- `explorationMenu()`: Offer BFS and DFS.
- `displayHistory()`: Display saved travel records.
- `saveData()`: Ask FileManager to save application data.
- `confirmExit()`: Confirm the exit choice if required.
- `cleanup()`: Perform required cleanup.

`main()` is also in `Smart_travel_Planner.cpp`. It creates the TravelPlanner object and starts the application.

---

## 4. How the Components Depend on Each Other

| Component | Uses | Purpose |
|---|---|---|
| LinkedList | Nodes and pointers | Basic dynamic collection |
| Stack | LinkedList | LIFO operations |
| Queue | LinkedList | FIFO operations |
| BST | Tree nodes and pointers | Location ID lookup |
| Location | Basic C++ data | Represents a destination |
| Edge | Basic C++ data and next pointer | Represents a route connection |
| Graph | Location, Edge, BST, and selected collection structures | Stores the travel network |
| Graph BFS | Queue | Breadth-first traversal |
| Graph DFS | Stack | Depth-first traversal |
| MinHeap | Array-based storage | Selects the smallest tentative route weight |
| RouteFinder | Graph and MinHeap | Calculates optimal routes |
| TravelRecord | Route result data | Represents a saved route search |
| FileManager | Graph and TravelRecord data | Loads and saves CSV data |
| TravelPlanner | All application components | Coordinates user operations |

### Responsibility rules

1. Graph owns and manages locations and route connections.
2. The BST indexes location IDs. It must stay synchronized with Graph.
3. Stack and Queue reuse LinkedList.
4. RouteFinder reads Graph. It does not modify the stored network during a route search.
5. MinHeap is a helper structure for RouteFinder. It does not store the permanent graph.
6. FileManager handles persistence. It does not decide which route is optimal.
7. TravelPlanner coordinates operations. It does not contain the internal algorithms of the other classes.
8. TravelRecord stores a result. It does not calculate the route itself.

---

## 5. Complete Application Workflow

### A. Startup

1. The program starts in `main()` inside `Smart_travel_Planner.cpp`.
2. `main()` creates a TravelPlanner object.
3. TravelPlanner calls `initialize()`.
4. FileManager loads Locations.csv.
5. Graph stores each valid location and inserts its ID into the BST.
6. FileManager loads Routes.csv.
7. Graph adds each valid route in both directions.
8. FileManager loads History.csv.
9. TravelPlanner displays the main menu.

### B. Location operations

1. The user selects location management.
2. TravelPlanner collects the location information.
3. TravelPlanner calls the appropriate Graph function.
4. Graph validates the ID and updates its location collection and BST.
5. The application reports success or explains why the operation failed.

When a location is removed, its route connections must also be removed. The location must also be removed from the BST, or marked inactive consistently if using soft deletion.

### C. Route operations

1. The user selects route management.
2. TravelPlanner collects the two location IDs and route values.
3. Graph checks that both locations exist and are active.
4. Graph creates or updates the connection in both directions.
5. The application reports the result.

### D. Route search

1. The user selects route search.
2. TravelPlanner asks for a source location, destination location, and preference.
3. TravelPlanner calls RouteFinder.
4. RouteFinder reads the relevant edges from Graph.
5. Dijkstra's algorithm uses MinHeap to process the next lowest tentative weight.
6. RouteFinder reconstructs the path.
7. RouteFinder calculates the total distance, time, and cost along that path.
8. TravelPlanner displays the result.
9. If the search is to be retained, TravelPlanner creates a TravelRecord and adds it to history.

### E. Graph exploration

1. The user selects BFS or DFS.
2. TravelPlanner asks for a starting location.
3. Graph performs BFS using Queue or DFS using Stack.
4. Graph returns or displays the traversal order.
5. TravelPlanner presents the result.

### F. Save and exit

1. The user selects exit.
2. TravelPlanner calls FileManager's save operations.
3. FileManager writes locations, routes, and history to their respective CSV files.
4. The application exits.

---

## 6. Main Menu Requirements

The console menu should provide these sections:

1. Location Management
   - Add location
   - Update location
   - Remove location
   - Search location
   - Display locations

2. Route Management
   - Add route
   - Update route
   - Remove route
   - Display routes

3. Route Finder
   - Shortest route
   - Fastest route
   - Cheapest route

4. Graph Exploration
   - BFS
   - DFS

5. Travel History
   - Display history
   - Save a route search if that is the chosen history policy

6. Save Data

7. Exit

Keep the interface console-based and straightforward. Validate user input and return to the relevant menu after an operation.

---

## 7. Testing Requirements

Each test file in `tests/` includes `../src/Structures.cpp` and has its own test `main()`. Compile each test separately.

### LinkedList
- Insert into an empty list and insert multiple elements.
- Search for present and missing values.
- Delete the head, tail, middle, and only element.
- Delete a value that does not exist.
- Confirm size and empty status.

### Stack
- Push multiple elements.
- Confirm LIFO order.
- Pop until empty.
- Test `peek()` on empty and non-empty stacks.

### Queue
- Enqueue multiple elements.
- Confirm FIFO order.
- Dequeue until empty.
- Test `peek()` on empty and non-empty queues.

### BST
- Insert values in different orders.
- Search for present and missing IDs.
- Delete a leaf, a node with one child, and a node with two children.
- Verify traversal orders.
- Test minimum, maximum, and empty tree.

### Graph
- Add and find locations.
- Reject duplicate IDs.
- Add bidirectional routes.
- Update and remove routes.
- Remove a location and verify its routes are removed.
- Test BFS and DFS with cycles and disconnected locations.

### MinHeap
- Insert values in different orders.
- Verify the minimum is at the root.
- Extract all values and confirm ascending order.
- Test empty and single-entry heaps.

### RouteFinder
- Find a route where multiple paths exist.
- Verify shortest, fastest, and cheapest preferences separately.
- Test an unreachable destination.
- Test source equal to destination.
- Verify the reconstructed path and all three totals.

### Integration
- Load data from CSV files.
- Save and reload changes.
- Check that invalid CSV rows do not crash the application.
- Run a complete user journey from startup to route search and exit.

---

## 8. Important Project Rules

- Keep all data structure and supporting class implementations in `Structures.cpp`.
- Keep application logic, TravelPlanner, menus, and `main()` in `Smart_travel_Planner.cpp`.
- Do not create additional class header or source files.
- Test files remain separate and include `../src/Structures.cpp`.
- Compile the application and each test separately.
- Implement required data structures manually. Do not replace them with STL equivalents such as `std::list`, `std::stack`, `std::queue`, `std::map`, `std::set`, or `std::priority_queue`.
- Use `vector` only where permitted, such as MinHeap's internal array storage. Confirm the instructor's STL restrictions.
- Use unique location IDs.
- Route distance, time, and cost must be non-negative.
- Keep bidirectional route entries consistent.
- Load locations before routes.
- Test each component before integrating it.
- Do not add advanced features until the core application works.

---

## 9. Expected Final Application

The completed Smart Travel Planner will allow users to manage a network of destinations, connect destinations with routes, explore the network using BFS and DFS, and calculate shortest, fastest, and cheapest routes using Dijkstra's algorithm.

The application will save locations, routes, and travel history in CSV files so that the data is available when the program is run again.

The project will demonstrate how the foundational data structures are implemented first and then combined into one functional C++ application while keeping the code in the two main source files selected for this project.
