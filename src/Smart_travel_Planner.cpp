#include "Structures.cpp"

class TravelPlanner
{
private:
    Graph graph;
    vector<TravelRecord> history;

        int getValidInt(string prompt, int min, int max)
    {
        int value;
        while (true)
        {
            cout << prompt;
            cin >> value;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter an integer.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (value < min || value > max)
            {
                cout << "Enter a value between "
                     << min << " and " << max << ".\n";
                continue;
            }

            return value;
        }
    }

    double getValidDouble(string prompt, bool allowZero)
    {
        double value;
        while (true)
        {
            cout << prompt;
            cin >> value;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Invalid input! Enter a valid number.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!isfinite(value) ||
                (allowZero ? value < 0 : value <= 0))
            {
                cout << (allowZero ? "Value cannot be negative.\n"
                                   : "Value must be greater than zero.\n");
                continue;
            }
            return value;
        }
    }

    string getValidString(string prompt)
    {
        string value;
        while (true)
        {
            cout << prompt;
            getline(cin >> ws, value);

            if (value.find_first_not_of(" \t\r\n") == string::npos)
            {
                cout << "Input cannot be empty. Try again.\n";
                continue;
            }
        
            bool isNumber = true;
            for (char ch : value)
            {
                if (!isdigit(ch) && ch != '-' && ch != '.')
                {
                    isNumber = false;
                    break;
                }
            }
            if (isNumber)
            {
                cout << "Name cannot be a number. Try again.\n";
                continue;
            }
            return value;
        }
    }               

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
            choice = getValidInt("Choose: ", 1, 6);

            if (choice == 1)
            {
                int id;
                string name, region;
                
                id = getValidInt("Enter ID: ", 1, INT_MAX);
                if (graph.findLocationById(id))
                {
                    cout << "Location ID already exists!\n";
                    continue;
                }
                name = getValidString("Enter Name: ");
                if (graph.findLocationByName(name))
                {
                    cout << "Location name already exists!\n";
                    continue;
                }
                region = getValidString("Enter Region: ");
                graph.addLocation(Location(id, name, region, true));
            }
            else if(choice == 2)
            {
                int id;
                string name, region;
                
                id = getValidInt("Enter ID to update: ", 1, INT_MAX);
                Location *loc = graph.findLocationById(id);
                if (!loc)
                {
                    cout << "Location not found!\n";
                    continue;
                }
                
                name = getValidString("Enter new Name: ");
                Location *existing = graph.findLocationByName(name);
                if (existing && existing->id != id)
                {
                    cout << "Another location already has this name!\n";
                    continue;
                }   
                region = getValidString("Enter new Region: ");
                graph.updateLocation(id, name, region, true);
            }
            else if (choice == 3)
            {
                int id = getValidInt("Enter ID to remove: ", 1, INT_MAX);
                if (!graph.findLocationById(id))
                {
                    cout << "Location not found!\n";
                    continue;
                }
            graph.removeLocation(id);
            }
            else if (choice == 4)
            {
                int id;
                cout << "Enter ID to search: ";
                id = getValidInt("Enter ID to search: ", 1, INT_MAX);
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
        string name = getValidString(prompt);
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
            choice = getValidInt("Choose: ", 1, 5);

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
                if (src == dst)
                {   
                    cout << "Source and destination cannot be the same!\n";
                    continue;
                }
                dist = getValidDouble("Enter Distance (km): ", false);
                time = getValidDouble("Enter Time (hours): ", false);
                cost = getValidDouble("Enter Cost: ", true);
                graph.addRoute(src, dst, dist, time, cost);
            }
            else if (choice == 2)
            {
                int src, dst;
                double dist, time, cost;
                src = getValidInt("Enter Source ID: ", 1, INT_MAX);
                if (!graph.findLocationById(src))
                {
                    cout << "Source city does not exist!\n";
                    continue;
                }

                dst = getValidInt("Enter Destination ID: ", 1, INT_MAX);
                if (!graph.findLocationById(dst))
                {
                    cout << "Destination city does not exist!\n";
                    continue;
                }   
                if(src == dst)
                {
                    cout << "Source and destination cannot be the same!\n";
                    continue;
                }
                dist = getValidDouble("Enter new Distance: ", false);
                time = getValidDouble("Enter new Time: ", false);
                cost = getValidDouble("Enter new Cost: ", true);
                graph.updateRoute(src, dst, dist, time, cost);
            }
            else if (choice == 3)
            {
                int src, dst;
                src = getValidInt("Enter Source ID: ", 1, INT_MAX);
                if(!graph.findLocationById(src))
                {
                    cout << "Source city does not exist!\n";
                    continue;
                }
                dst = getValidInt("Enter Destination ID: ", 1, INT_MAX);
                if(!graph.findLocationById(dst))
                {
                    cout << "Destination city does not exist!\n";
                    continue;
                }
                if (src == dst)
                {
                    cout << "Source and destination cannot be the same!\n";
                    continue;
                }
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
        srcName = getValidString("Enter Source City: ");
        dstName = getValidString("Enter Destination City: ");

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
        if (srcLoc->id == dstLoc->id)
        {
            cout << "Source and destination cannot be the same!\n";
            return;
        }

        int src = srcLoc->id;
        int dst = dstLoc->id;
        int choice;
        cout << "Preference: 1. Shortest  2. Fastest  3. Cheapest\nChoose: ";
        choice = getValidInt("Choose: ", 1, 3);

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

            int save = getValidInt("Save to history? (1: Yes, 0: No): ", 0, 1);
            if (save == 1)
            {
                history.push_back(TravelRecord(src, dst, pref, res.path,
                                res.totalDistance, res.totalTime, res.totalCost));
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
        startName = getValidString("Enter Starting City: ");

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
        choice = getValidInt("Choose: ", 1, 2);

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
            choice = getValidInt("Choose an option: ", 1, 6);
            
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