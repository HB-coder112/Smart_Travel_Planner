# Smart Travel Planner

A C++ application for managing cities and the routes between them. It finds the shortest, fastest or cheapest route using Dijkstra's algorithm, and most data structures are built from scratch.

The project has **two interfaces** that share the same backend and the same data files:

| Version | File | Description |
|---|---|---|
| Console version | `src/Smart_travel_Planner.cpp` | Simple numbered text menus |
| Terminal interface (TUI) | `src/TravelTUI.cpp` | Full screen interface with panels, colours and keyboard navigation |

## Features

* **Location management:** add, update, remove, search and display cities.
* **Route management:** add, update, remove and display routes by city name.
* **Route finder:** find the shortest, fastest or cheapest route between two cities.
* **Route comparison:** the TUI shows all three preferences side by side.
* **Graph exploration:** visit all reachable cities using BFS or DFS.
* **Travel history:** save the routes you have searched.
* **Dashboard:** the TUI shows totals, the busiest cities and recent searches.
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
├── assests/
│   ├── Locations.csv
│   ├── Routes.csv
│   └── History.csv    
├── src/
│   ├── Structures.cpp              (data structures, graph and file handling)
│   ├── Smart_travel_Planner.cpp    (console version)
│   └── TravelTUI.cpp               (terminal interface version)
├── tests/
└── README.md
```

Both versions include `Structures.cpp`, so compile only the file of the version you want to run.

## Get the Project

Clone the repository with Git:

```bash
git clone https://github.com/HB-coder112/Smart_Travel_Planner.git
cd Smart_Travel_Planner
```

You can also download it without Git. Open the [repository page](https://github.com/HB-coder112/Smart_Travel_Planner), click **Code**, then choose **Download ZIP** and extract the file.

## Build and Run

You need a C++ compiler that supports C++17, such as g++. Always run the program from the project's main folder. Otherwise it cannot find the `data` folder.

### Console version

```bash
g++ -std=c++17 src/Smart_travel_Planner.cpp -o planner
./planner
```

On Windows, run `planner.exe` instead of `./planner`.

### Terminal interface (TUI)

The TUI needs the **ncurses** library.

**Windows (MSYS2 UCRT64 terminal)**

Install Library
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-ncurses
```

```bash
g++ -std=c++17 src/TravelTUI.cpp -o planner-tui -DNCURSES_STATIC -lncursesw
./planner-tui
```

**Linux (Ubuntu)**

```bash
sudo apt install g++ libncurses-dev
g++ -std=c++17 src/TravelTUI.cpp -o planner-tui -lncursesw
./planner-tui
```

On Linux, change the include line in `TravelTUI.cpp` from `#include <ncurses/ncurses.h>` to `#include <ncurses.h>`.

Make the terminal window at least **62 columns by 18 rows**. A maximized window is best.

### Quick option for Windows

If you do not want to install a compiler, download `Smart_Travel_Planner_Windows.zip` from the
[Releases](https://github.com/HB-coder112/Smart_Travel_Planner/releases) page and extract it.
Keep `planner-tui.exe` next to the `assets` folder and run it from that folder.


## Using the Console Version

```text
1. Location Management
2. Route Management
3. Route Finder
4. Explore Connected Cities
5. Travel History
6. Save Data & Exit
```

Choose option **6** to keep your changes.

## Using the TUI

The left side is the menu and the right side shows the selected page. Press **Tab** to move between them. Pressing **q** saves your changes and quits.

| Screen | Keys |
|---|---|
| Menu | `↑` `↓` move, `Enter` open, `1` to `6` jump to a page, `Tab` switch pane |
| Locations | `a` add, `e` edit, `d` delete, `/` search, `r` reset search |
| Routes | `a` add, `e` edit, `d` delete, `↑` `↓` scroll |
| Find Route | `↑` `↓` change field, `←` `→` change preference, `Enter` or `f` find, `s` save to history |
| Explore | `Enter` choose a start city, `b` BFS, `d` DFS |
| History | `↑` `↓` scroll, `c` clear history |

In pop up windows, type to search or enter a value, press **Enter** to accept and **Esc** to cancel.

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

Distance is in kilometres, time is in hours and cost is in Pakistani rupees. Names and regions must not contain commas.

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