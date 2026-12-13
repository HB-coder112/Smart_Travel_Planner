# Smart Travel Planner

A console application developed in C++ for managing cities and the routes between them. It finds the shortest, fastest or cheapest route using Dijkstra's algorithm, and most data structures are built from scratch.

## Features

* **Location management:** add, update, remove, search and display cities.
* **Route management:** add, update, remove and display routes by city name.
* **Route finder:** find the shortest, fastest or cheapest route between two cities.
* **Graph exploration:** visit all reachable cities using BFS or DFS.
* **Travel history:** save the routes you have searched.
* **File storage:** load data from CSV files and save it on exit.

City names are not case sensitive, and two cities cannot have the same id or name.

## Data Structures

| Structure | Used for |
|---|---|
| Linked List | Storing cities, and the routes of each city |
| Stack | Depth First Search |
| Queue | Breadth First Search |
| Binary Search Tree | Checking whether a city ID already exists |
| Min Heap | Selecting the next city in Dijkstra's algorithm |
| Graph (adjacency list) | Representing the road network |

## How Route Finding Works

| Preference | Value that Dijkstra minimizes |
|---|---|
| Shortest | Distance (km) |
| Fastest | Travel time (hours) |
| Cheapest | Travel cost (PKR) |

Routes work in both directions.

## Project Structure

```text
Smart_Travel_Planner/
├── data/
│   ├── Locations.csv
│   ├── Routes.csv
│   └── History.csv              (created by the program)
├── src/
│   ├── Structures.cpp           (data structures and file handling)
│   └── Smart_travel_Planner.cpp (menus and main function)
├── tests/
└── README.md
```
## Get the Project

Clone the repository with Git:

```bash
git clone https://github.com/HB-coder112/Smart_Travel_Planner.git
cd Smart_Travel_Planner
```

You can also download it without Git. Open the [repository page](https://github.com/HB-coder112/Smart_Travel_Planner), click **Code**, then choose **Download ZIP** and extract the file.

## Build and Run

You need a C++ compiler that supports C++11 or later, such as g++. Run these commands from the project's main folder:

```bash
g++ -std=c++17 src/Smart_travel_Planner.cpp -o planner
./planner
```

On Windows, run `planner.exe` instead of `./planner`.

Compile only `Smart_travel_Planner.cpp`, because it already includes `Structures.cpp`.

**Important:** Always run the program from the main folder. Otherwise it cannot find the `data` folder.

## Main Menu

```text
1. Location Management
2. Route Management
3. Route Finder
4. Explore Connected Cities
5. Travel History
6. Save Data & Exit
```

Choose option **6** to keep your changes.

## Data File Format

`Locations.csv`

```csv
ID,Name,Region,Active
1,Lahore,Punjab,1
```

`Routes.csv`

```csv
SourceID,DestinationID,Distance,Time,Cost
1,33,40,0.8,1200
```

Distance is in kilometres, time is in hours and cost is in Pakistani rupees.

## About the Data

The sample data covers cities across Pakistan. The values are **approximate** and are not official National Highway Authority data. Distances come from travel websites and estimates. Time is based on assumed average speeds, and cost is an estimate for a private car including fuel and toll.

## Testing

Each file in `tests/` can be compiled on its own. For example:

```bash
g++ -std=c++17 tests/testBST.cpp -o testBST
./testBST
```
## Developers

<p align="center">Developed with ❤️ by</p>

<table align="center">
  <tr>
    <th>Name</th>
    <th>Registration Number</th>
  </tr>
  <tr>
    <td>Mudassir</td>
    <td>FA25-BCS-046</td>
  </tr>
  <tr>
    <td>Abdullah</td>
    <td>FA25-BCS-049</td>
  </tr>
  <tr>
    <td>Hamid</td>
    <td>FA25-BCS-103</td>
  </tr>
  <tr>
    <td>Danish</td>
    <td>FA25-BCS-115</td>
  </tr>
</table>

<p align="center">
  &copy; 2026 Smart Travel Planner. All rights reserved.
</p>