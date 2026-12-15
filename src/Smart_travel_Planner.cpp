#include "Structures.cpp"

class TravelPlanner
{
private:
    Graph graph;
    vector<TravelRecord> history;

    void initialize()
    {
        FileManager::loadLocations(graph);
        FileManager::loadRoutes(graph);
        FileManager::loadHistory(history);
    }

    void displayMainMenu()
    {
        cout << "\n=== Smart Travel Planner ===\n";
        cout << "1. Location Management\n";
        cout << "2. Route Management\n";
        cout << "3. Route Finder\n";
        cout << "4. Explore Connected Cities\n";
        cout << "5. Travel History\n";
        cout << "6. Save Data & Exit\n";
        cout << "Choose an option: ";
    }

    void locationMenu()
    {
        int choice;
        do
        {
            cout << "\n--- Location Management ---\n";
            cout << "1. Add Location\n";
            cout << "2. Update Location\n";
            cout << "3. Remove Location\n";
            cout << "4. Search Location\n";
            cout << "5. Display Locations\n";
            cout << "6. Back to Main Menu\n";
            cout << "Choose: ";
            cin >> choice;

            if (choice == 1)
            {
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
            else if (choice == 2)
            {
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
            else if (choice == 3)
            {
                int id;
                cout << "Enter ID to remove: ";
                cin >> id;
                graph.removeLocation(id);
            }
            else if (choice == 4)
            {
                int id;
                cout << "Enter ID to search: ";
                cin >> id;
                Location *loc = graph.findLocationById(id);
                if (loc)
                    cout << "Found: " << loc->name << " in " << loc->region << "\n";
                else
                    cout << "Not found.\n";
            }
            else if (choice == 5)
            {
                graph.displayLocations();
            }
        } while (choice != 6);
    }
    int askCityID(const string &prompt)
    {
        string name;
        cout << prompt;
        getline(cin >> ws, name);

        Location *loc = graph.findLocationByName(name);
        if (!loc)
        {
            cout << "City not found: " << name << "\n";
            return -1;
        }
        return loc->id;
    }

    void routeMenu()
    {
        int choice;
        do
        {
            cout << "\n--- Route Management ---\n";
            cout << "1. Add Route\n";
            cout << "2. Update Route\n";
            cout << "3. Remove Route\n";
            cout << "4. Display Routes\n";
            cout << "5. Back to Main Menu\n";
            cout << "Choose: ";
            cin >> choice;

            if (choice == 1)
            {
                int src, dst;
                double dist, time, cost;
                src = askCityID("Enter Source City: ");
                if (src == -1)
                    continue;
                dst = askCityID("Enter Destination City: ");
                if (dst == -1)
                    continue;
                cout << "Enter Distance (km): ";
                cin >> dist;
                cout << "Enter Time (hours): ";
                cin >> time;
                cout << "Enter Cost: ";
                cin >> cost;
                graph.addRoute(src, dst, dist, time, cost);
            }
            else if (choice == 2)
            {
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
            else if (choice == 3)
            {
                int src, dst;
                cout << "Enter Source ID: ";
                cin >> src;
                cout << "Enter Destination ID: ";
                cin >> dst;
                graph.removeRoute(src, dst);
            }
            else if (choice == 4)
            {
                graph.displayRoutes();
            }
        } while (choice != 5);
    }

    void routeSearchMenu()
    {
        string srcName, dstName;
        cout << "Enter Source City: ";
        getline(cin >> ws, srcName);
        cout << "Enter Destination City: ";
        getline(cin >> ws, dstName);

        Location *srcLoc = graph.findLocationByName(srcName);
        Location *dstLoc = graph.findLocationByName(dstName);
        if (!srcLoc)
        {
            cout << "City not found: " << srcName << "\n";
            return;
        }
        if (!dstLoc)
        {
            cout << "City not found: " << dstName << "\n";
            return;
        }

        int src = srcLoc->id;
        int dst = dstLoc->id;
        int choice;
        cout << "Preference: 1. Shortest  2. Fastest  3. Cheapest\nChoose: ";
        cin >> choice;

        string pref;
        if (choice == 1)
            pref = "Shortest";
        else if (choice == 2)
            pref = "Fastest";
        else if (choice == 3)
            pref = "Cheapest";
        else
        {
            cout << "Invalid preference choice.\n";
            return;
        }

        RouteFinder::RouteResult res = RouteFinder::findRoute(graph, src, dst, pref);

        if (res.found)
        {
            cout << "\n--- Route Found ---\n";
            cout << "Path: ";
            for (int id : res.path)
            {
                Location *loc = graph.findLocationById(id);
                cout << (loc ? loc->name : to_string(id)) << " -> ";
            }
            cout << "End\n";
            cout << "Total Distance: " << res.totalDistance << " km\n";
            cout << "Total Time: " << res.totalTime << " hours\n";
            cout << "Total Cost: " << res.totalCost << "\n";

            cout << "Save to history? (1: Yes, 0: No): ";
            int save;
            cin >> save;
            if (save == 1)
            {
                history.push_back(TravelRecord(src, dst, pref, res.path, res.totalDistance, res.totalTime, res.totalCost));
                cout << "Saved to history.\n";
            }
        }
        else
        {
            cout << "No route found.\n";
        }
    }

    void explorationMenu()
    {
        string startName;
        cout << "Enter Starting City: ";
        getline(cin >> ws, startName);

        Location *startLoc = graph.findLocationByName(startName);
        if (!startLoc)
        {
            cout << "City not found: " << startName << "\n";
            return;
        }

        int startID = startLoc->id;
        int choice;
        cout << "1. Nearby Cities First (BFS)\n";
        cout << "2. Follow Each Path Deeply (DFS)\n";
        cout << "Choose: ";
        cin >> choice;

        vector<int> result;
        if (choice == 1)
        {
            result = graph.BFS(startID);
            cout << "Cities (nearest by stops first): ";
        }
        else if (choice == 2)
        {
            result = graph.DFS(startID);
            cout << "Cities (path by path): ";
        }
        else
        {
            cout << "Invalid choice.\n";
            return;
        }

        for (int id : result)
        {
            Location *loc = graph.findLocationById(id);
            cout << (loc ? loc->name : to_string(id)) << " ";
        }
        cout << "\n";
    }

    void historyMenu()
    {
        cout << "\n--- Travel History ---\n";
        if (history.empty())
        {
            cout << "No history records.\n";
            return;
        }
        for (size_t i = 0; i < history.size(); ++i)
        {
            const auto &rec = history[i];
            cout << (i + 1) << ". " << rec.preference << " route from "
                 << rec.sourceID << " to " << rec.destID
                 << " | Dist: " << rec.totalDistance
                 << " | Time: " << rec.totalTime
                 << " | Cost: " << rec.totalCost << "\n";
        }
    }

public:
    void run()
    {
        initialize();
        int choice;
        do
        {
            displayMainMenu();
            cin >> choice;
            if (!choice)
                return;
            switch (choice)
            {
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

int main()
{
    TravelPlanner planner;
    planner.run();
    return 0;
}