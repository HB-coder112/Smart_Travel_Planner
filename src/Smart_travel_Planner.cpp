#include "Structures.cpp"

class TravelPlanner {
private:
    Graph graph;
    vector<TravelRecord> history;

    void initialize() {
        FileManager::loadLocations(graph);
        FileManager::loadRoutes(graph);
        FileManager::loadHistory(history);
    }

    void displayMainMenu() {
        cout << "\n=== Smart Travel Planner ===\n";
        cout << "1. Location Management\n";
        cout << "2. Route Management\n";
        cout << "3. Route Finder\n";
        cout << "4. Graph Exploration\n";
        cout << "5. Travel History\n";
        cout << "6. Save Data & Exit\n";
        cout << "Choose an option: ";
    }

    void locationMenu() {
        int choice;
        do {
            cout << "\n--- Location Management ---\n";
            cout << "1. Add Location\n";
            cout << "2. Update Location\n";
            cout << "3. Remove Location\n";
            cout << "4. Search Location\n";
            cout << "5. Display Locations\n";
            cout << "6. Back to Main Menu\n";
            cout << "Choose: ";
            cin >> choice;

            if (choice == 1) {
                int id;
                string name, region;
                cout << "Enter ID: ";
                cin >> id;
                cout << "Enter Name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter Region: ";
                getline(cin, region);
                graph.addLocation(Location(id, name, region, true));
            }
            else if (choice == 2) {
                int id;
                string name, region;
                cout << "Enter ID to update: ";
                cin >> id;
                cout << "Enter new Name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter new Region: ";
                getline(cin, region);
                graph.updateLocation(id, name, region, true);
            }
            else if (choice == 3) {
                int id;
                cout << "Enter ID to remove: ";
                cin >> id;
                graph.removeLocation(id);
            }
            else if (choice == 4) {
                int id;
                cout << "Enter ID to search: ";
                cin >> id;
                Location* loc = graph.findLocationById(id);
                if (loc)
                    cout << "Found: " << loc->name << " in " << loc->region << "\n";
                else
                    cout << "Not found.\n";
            }
            else if (choice == 5) {
                graph.displayLocations();
            }
        } while (choice != 6);
    }

    void routeMenu() {
        int choice;
        do {
            cout << "\n--- Route Management ---\n";
            cout << "1. Add Route\n";
            cout << "2. Update Route\n";
            cout << "3. Remove Route\n";
            cout << "4. Display Routes\n";
            cout << "5. Back to Main Menu\n";
            cout << "Choose: ";
            cin >> choice;

            if (choice == 1) {
                int src, dst;
                double dist, time, cost;
                cout << "Enter Source ID: ";
                cin >> src;
                cout << "Enter Destination ID: ";
                cin >> dst;
                cout << "Enter Distance (km): ";
                cin >> dist;
                cout << "Enter Time (hours): ";
                cin >> time;
                cout << "Enter Cost: ";
                cin >> cost;
                graph.addRoute(src, dst, dist, time, cost);
            }
            else if (choice == 2) {
                int src, dst;
                double dist, time, cost;
                cout << "Enter Source ID: ";
                cin >> src;
                cout << "Enter Destination ID: ";
                cin >> dst;
                cout << "Enter new Distance: ";
                cin >> dist;
                cout << "Enter new Time: ";
                cin >> time;
                cout << "Enter new Cost: ";
                cin >> cost;
                graph.updateRoute(src, dst, dist, time, cost);
            }
            else if (choice == 3) {
                int src, dst;
                cout << "Enter Source ID: ";
                cin >> src;
                cout << "Enter Destination ID: ";
                cin >> dst;
                graph.removeRoute(src, dst);
            }
            else if (choice == 4) {
                graph.displayRoutes();
            }
        } while (choice != 5);
    }

    void routeSearchMenu() {
        int src, dst, choice;
        cout << "Enter Source ID: ";
        cin >> src;
        cout << "Enter Destination ID: ";
        cin >> dst;
        cout << "Preference: 1. Shortest  2. Fastest  3. Cheapest\nChoose: ";
        cin >> choice;

        string pref;
        if (choice == 1) pref = "Shortest";
        else if (choice == 2) pref = "Fastest";
        else if (choice == 3) pref = "Cheapest";
        else {
            cout << "Invalid preference choice.\n";
            return;
        }

        RouteFinder::RouteResult res = RouteFinder::findRoute(graph, src, dst, pref);

        if (res.found) {
            cout << "\n--- Route Found ---\n";
            cout << "Path: ";
            for (int id : res.path) {
                Location* loc = graph.findLocationById(id);
                cout << (loc ? loc->name : to_string(id)) << " -> ";
            }
            cout << "End\n";
            cout << "Total Distance: " << res.totalDistance << " km\n";
            cout << "Total Time: " << res.totalTime << " hours\n";
            cout << "Total Cost: " << res.totalCost << "\n";

            cout << "Save to history? (1: Yes, 0: No): ";
            int save;
            cin >> save;
            if (save == 1) {
                history.push_back(TravelRecord(src, dst, pref, res.path, res.totalDistance, res.totalTime, res.totalCost));
                cout << "Saved to history.\n";
            }
        }
        else {
            cout << "No route found.\n";
        }
    }

    void explorationMenu() {
        int choice, startID;
        cout << "Enter Starting Location ID: ";
        cin >> startID;
        cout << "Choose: 1. BFS  2. DFS\n";
        cin >> choice;

        vector<int> result;
        if (choice == 1) {
            result = graph.BFS(startID);
            cout << "BFS Traversal: ";
        }
        else if (choice == 2) {
            result = graph.DFS(startID);
            cout << "DFS Traversal: ";
        }
        else {
            cout << "Invalid choice.\n";
            return;
        }

        for (int id : result) {
            Location* loc = graph.findLocationById(id);
            cout << (loc ? loc->name : to_string(id)) << " ";
        }
        cout << "\n";
    }

    void historyMenu() {
        cout << "\n--- Travel History ---\n";
        if (history.empty()) {
            cout << "No history records.\n";
            return;
        }
        for (size_t i = 0; i < history.size(); ++i) {
            const auto& rec = history[i];
            cout << (i + 1) << ". " << rec.preference << " route from "
                 << rec.sourceID << " to " << rec.destID
                 << " | Dist: " << rec.totalDistance
                 << " | Time: " << rec.totalTime
                 << " | Cost: " << rec.totalCost << "\n";
        }
    }

public:
    void run() {
        initialize();
        int choice;
        do {
            displayMainMenu();
            cin >> choice;
            switch (choice) {
                case 1:
                    locationMenu();
                    break;
                case 2:
                    routeMenu();
                    break;
                case 3:
                    routeSearchMenu();
                    break;
                case 4:
                    explorationMenu();
                    break;
                case 5:
                    historyMenu();
                    break;
                case 6:
                    FileManager::saveLocations(graph);
                    FileManager::saveRoutes(graph);
                    FileManager::saveHistory(history);
                    cout << "Data saved successfully. Exiting...\n";
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } while (choice != 6);
    }
};

int main() {
    TravelPlanner planner;
    planner.run();
    return 0;
}