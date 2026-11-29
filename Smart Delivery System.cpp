#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <climits>
#include <algorithm>
#include <string>
#include <ctime>
#include <functional>
#include <limits>
#include <cstdlib> // for system()

using namespace std;

const int TIME_RATIO = 12;
const int BOOKING_DURATION_VIRTUAL_SECONDS = 2 * 60 * 60;      // manual booking (menu 3)
const int ORDER_BOOKING_DURATION_VIRTUAL_SECONDS = 1 * 60 * 60; // food order booking (1 virtual hour)

struct Edge
{
    string from;
    string to;
    int weight;
};

struct MenuItem
{
    string name;
    int price;
};

using Graph = map<string, vector<pair<string, int>>>;
using FoodMenus = map<string, vector<MenuItem>>;

// ----------------------------------------------------
// Clear the console screen
// ----------------------------------------------------
void clearScreen()
{
#ifdef _WIN32
    system("cls"); // Windows
#else
    system("clear"); // Linux/Mac
#endif
}

// ----------------------------------------------------
// Safe integer input (returns -1 on invalid input)
// ----------------------------------------------------
int readInt()
{
    int value;

    if (!(cin >> value))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }

    return value;
}

// ----------------------------------------------------
// Dijkstra's shortest-path algorithm
// ----------------------------------------------------
void dijkstra(
    const Graph &graph,
    const string &start,
    map<string, int> &distance,
    map<string, string> &previous)
{
    distance.clear();
    previous.clear();

    for (const auto &node : graph)
    {
        distance[node.first] = INT_MAX;
    }

    distance[start] = 0;

    priority_queue<
        pair<int, string>,
        vector<pair<int, string>>,
        greater<pair<int, string>>>
        pq;

    pq.push({0, start});

    while (!pq.empty())
    {
        int currentDistance = pq.top().first;
        string currentNode = pq.top().second;
        pq.pop();

        if (currentDistance > distance[currentNode])
        {
            continue;
        }

        for (const auto &neighbor : graph.at(currentNode))
        {
            string nextNode = neighbor.first;
            int roadDistance = neighbor.second;

            int newDistance = currentDistance + roadDistance;

            if (newDistance < distance[nextNode])
            {
                distance[nextNode] = newDistance;
                previous[nextNode] = currentNode;
                pq.push({newDistance, nextNode});
            }
        }
    }
}

// ----------------------------------------------------
// Get the shortest path as a vector
// ----------------------------------------------------
vector<string> getPath(
    const map<string, string> &previous,
    const string &start,
    const string &destination)
{
    vector<string> path;
    string current = destination;

    while (current != start)
    {
        path.push_back(current);

        if (previous.find(current) == previous.end())
        {
            return {};
        }

        current = previous.at(current);
    }

    path.push_back(start);
    reverse(path.begin(), path.end());

    return path;
}

// ----------------------------------------------------
// Print path
// ----------------------------------------------------
void printPath(const vector<string> &path)
{
    for (size_t i = 0; i < path.size(); i++)
    {
        cout << path[i];

        if (i != path.size() - 1)
        {
            cout << " -> ";
        }
    }

    cout << endl;
}

// ----------------------------------------------------
// Prim's Minimum Spanning Tree algorithm
// ----------------------------------------------------
void primMST(const Graph &graph)
{
    if (graph.empty())
    {
        return;
    }

    string startNode = graph.begin()->first;

    set<string> visited;

    priority_queue<
        pair<int, pair<string, string>>,
        vector<pair<int, pair<string, string>>>,
        greater<pair<int, pair<string, string>>>>
        pq;

    vector<Edge> mstEdges;
    int totalNetworkDistance = 0;

    visited.insert(startNode);

    for (const auto &neighbor : graph.at(startNode))
    {
        pq.push({neighbor.second,
                 {startNode, neighbor.first}});
    }

    while (!pq.empty() && mstEdges.size() < graph.size() - 1)
    {
        int weight = pq.top().first;
        string from = pq.top().second.first;
        string to = pq.top().second.second;

        pq.pop();

        if (visited.count(to))
        {
            continue;
        }

        visited.insert(to);

        mstEdges.push_back({from, to, weight});
        totalNetworkDistance += weight;

        for (const auto &neighbor : graph.at(to))
        {
            if (!visited.count(neighbor.first))
            {
                pq.push({neighbor.second,
                         {to, neighbor.first}});
            }
        }
    }

    cout << "\n========== MINIMUM DELIVERY NETWORK ==========\n";

    for (const auto &edge : mstEdges)
    {
        cout << edge.from << " -> "
             << edge.to << " : "
             << edge.weight << " distance units\n";
    }

    cout << "\nTotal Minimum Network Distance: "
         << totalNetworkDistance
         << " distance units\n";
}

// ----------------------------------------------------
// Show delivery-man status
// ----------------------------------------------------
void showDeliveryManStatus(
    const map<string, time_t> &deliveryManBusyUntil)
{
    cout << "\n========== DELIVERY MAN STATUS ==========\n";

    time_t currentTime = time(nullptr);
    bool anyFree = false;

    for (const auto &deliveryMan : deliveryManBusyUntil)
    {
        if (currentTime >= deliveryMan.second)
        {
            cout << deliveryMan.first << " -> FREE NOW\n";
            anyFree = true;
        }
        else
        {
            double remainingRealSeconds =
                difftime(deliveryMan.second, currentTime);

            double remainingVirtualSeconds =
                remainingRealSeconds * TIME_RATIO;

            cout << deliveryMan.first
                 << " -> BOOKED | Free in: "
                 << remainingVirtualSeconds / 3600.0
                 << " virtual hours ("
                 << remainingRealSeconds
                 << " real seconds)\n";
        }
    }

    if (!anyFree)
    {
        cout << "\nNo delivery man is free right now.\n";
    }
}

// ----------------------------------------------------
// Book a delivery man (manual booking)
// ----------------------------------------------------
void bookDeliveryMan(
    map<string, time_t> &deliveryManBusyUntil)
{
    time_t currentTime = time(nullptr);

    vector<string> freeDeliveryMen;

    for (const auto &deliveryMan : deliveryManBusyUntil)
    {
        if (currentTime >= deliveryMan.second)
        {
            freeDeliveryMen.push_back(deliveryMan.first);
        }
    }

    if (freeDeliveryMen.empty())
    {
        cout << "\nNo delivery man is available at this moment.\n";
        return;
    }

    cout << "\n========== AVAILABLE DELIVERY MEN ==========\n";

    for (size_t i = 0; i < freeDeliveryMen.size(); i++)
    {
        cout << i + 1 << ". "
             << freeDeliveryMen[i] << endl;
    }

    cout << "\nSelect a delivery man: ";

    int choice = readInt();

    clearScreen();

    if (choice < 1 ||
        choice > static_cast<int>(freeDeliveryMen.size()))
    {
        cout << "\nInvalid selection.\n";
        return;
    }

    string selectedDeliveryMan =
        freeDeliveryMen[choice - 1];

    int bookingDurationRealSeconds =
        BOOKING_DURATION_VIRTUAL_SECONDS / TIME_RATIO;

    deliveryManBusyUntil[selectedDeliveryMan] =
        currentTime + bookingDurationRealSeconds;

    cout << "\n"
         << selectedDeliveryMan
         << " has been booked successfully.\n";

    cout << "Booking duration: 2 virtual hours.\n";

    cout << "The delivery man will be available again after "
         << bookingDurationRealSeconds
         << " real seconds.\n";
}

// ----------------------------------------------------
// Find the first free delivery man (empty string if none)
// ----------------------------------------------------
string findFreeDeliveryMan(
    const map<string, time_t> &deliveryManBusyUntil)
{
    time_t currentTime = time(nullptr);

    for (const auto &deliveryMan : deliveryManBusyUntil)
    {
        if (currentTime >= deliveryMan.second)
        {
            return deliveryMan.first;
        }
    }

    return "";
}

// ----------------------------------------------------
// Order food: restaurant -> food menu -> location -> payment
// ----------------------------------------------------
void orderFood(
    const Graph &graph,
    const map<int, string> &locationMenu,
    const map<string, string> &restaurants,
    const FoodMenus &foodMenus,
    map<string, time_t> &deliveryManBusyUntil)
{
    while (true)
    {
        // ---------- Restaurant selection ----------
        cout << "\n========== RESTAURANTS ==========\n";

        vector<string> restaurantNames;
        int restaurantNumber = 1;

        for (const auto &restaurant : restaurants)
        {
            cout << restaurantNumber << ". "
                 << restaurant.first
                 << " - Location: "
                 << restaurant.second
                 << endl;

            restaurantNames.push_back(restaurant.first);
            restaurantNumber++;
        }

        cout << "0. Back to main menu\n";
        cout << "\nSelect a restaurant: ";

        int restaurantChoice = readInt();

        clearScreen();

        if (restaurantChoice == 0)
        {
            return;
        }

        if (restaurantChoice < 1 ||
            restaurantChoice > static_cast<int>(restaurantNames.size()))
        {
            cout << "\nInvalid restaurant selection.\n";
            continue;
        }

        string selectedRestaurant = restaurantNames[restaurantChoice - 1];
        string restaurantLocation = restaurants.at(selectedRestaurant);
        const vector<MenuItem> &menu = foodMenus.at(selectedRestaurant);

        // ---------- Food menu ----------
        cout << "\n========== FOOD MENU: "
             << selectedRestaurant
             << " ==========\n";

        for (size_t i = 0; i < menu.size(); i++)
        {
            cout << i + 1 << ". "
                 << menu[i].name
                 << " (" << menu[i].price << " Tk)\n";
        }

        cout << "0. Choose another restaurant\n";
        cout << "\nSelect a food item: ";

        int foodChoice = readInt();

        clearScreen();

        if (foodChoice == 0)
        {
            continue; // back to restaurant list
        }

        if (foodChoice < 1 ||
            foodChoice > static_cast<int>(menu.size()))
        {
            cout << "\nInvalid food selection.\n";
            continue;
        }

        const MenuItem &selectedFood = menu[foodChoice - 1];

        // ---------- Delivery location ----------
        cout << "\n========== DELIVERY LOCATIONS ==========\n";

        for (const auto &location : locationMenu)
        {
            cout << location.first
                 << ". "
                 << location.second
                 << endl;
        }

        cout << "0. Choose another restaurant\n";
        cout << "\nSelect your delivery location: ";

        int destinationChoice = readInt();

        clearScreen();

        if (destinationChoice == 0)
        {
            continue; // back to restaurant list
        }

        if (destinationChoice < 1 ||
            destinationChoice > static_cast<int>(locationMenu.size()))
        {
            cout << "\nInvalid location selection.\n";
            continue;
        }

        string destination = locationMenu.at(destinationChoice);

        // ---------- Route ----------
        map<string, int> distance;
        map<string, string> previous;

        dijkstra(graph, restaurantLocation, distance, previous);

        if (distance[destination] == INT_MAX)
        {
            cout << "\nNo route is available.\n";
            continue;
        }

        // ---------- Delivery man ----------
        string deliveryMan = findFreeDeliveryMan(deliveryManBusyUntil);

        if (deliveryMan.empty())
        {
            cout << "\nSorry, no delivery man is available right now.\n";
            cout << "Please check the delivery-man status and try again later.\n";
            return;
        }

        int bookingDurationRealSeconds =
            ORDER_BOOKING_DURATION_VIRTUAL_SECONDS / TIME_RATIO;

        deliveryManBusyUntil[deliveryMan] =
            time(nullptr) + bookingDurationRealSeconds;

        vector<string> path =
            getPath(previous, restaurantLocation, destination);

        int pathDistance = distance[destination];
        int totalPayment = selectedFood.price + pathDistance;

        // ---------- Order summary ----------
        cout << "\n========== ORDER DETAILS ==========\n";

        cout << "Restaurant: " << selectedRestaurant << endl;
        cout << "Food: " << selectedFood.name
             << " (" << selectedFood.price << " Tk)\n";
        cout << "Pickup location: " << restaurantLocation << endl;
        cout << "Delivery location: " << destination << endl;

        cout << "\nTotal Distance: " << pathDistance
             << " distance units\n";

        cout << "Path to follow: ";
        printPath(path);

        cout << "\nDelivery man: " << deliveryMan
             << " (booked for 1 virtual hour, free again after "
             << bookingDurationRealSeconds
             << " real seconds)\n";

        cout << "\nYou have to pay: "
             << selectedFood.price << " (food price) + "
             << pathDistance << " (path distance) = "
             << totalPayment << " Tk\n";

        cout << "\nDelivery order created successfully.\n";

        return;
    }
}

// ----------------------------------------------------
// Main function
// ----------------------------------------------------
int main()
{
    vector<string> locationList =
        {
            "Rajshahi Court",
            "Amchottor",
            "Khorkhori Bypass",
            "Sapura",
            "Bornali",
            "Rajpara",
            "Laxmipur",
            "CNB",
            "Citycenter",
            "Zero Point",
            "Railgate",
            "Station",
            "Vodra",
            "Padma Abashik",
            "Talaimari",
            "Kazla",
            "Binodpur"};

    map<int, string> locationMenu;

    for (int i = 0; i < static_cast<int>(locationList.size()); i++)
    {
        locationMenu[i + 1] = locationList[i];
    }

    Graph graph;

    graph["Rajshahi Court"] =
        {
            {"Rajpara", 90},
            {"Bornali", 75},
            {"Amchottor", 162}};

    graph["Amchottor"] =
        {
            {"Rajshahi Court", 162},
            {"Sapura", 20},
            {"Khorkhori Bypass", 135}};

    graph["Khorkhori Bypass"] =
        {
            {"Amchottor", 135},
            {"Vodra", 40},
            {"Kazla", 44}};

    graph["Sapura"] =
        {
            {"Amchottor", 20},
            {"Railgate", 20}};

    graph["Bornali"] =
        {
            {"Laxmipur", 39},
            {"Railgate", 35},
            {"Rajshahi Court", 75}};

    graph["Rajpara"] =
        {
            {"Rajshahi Court", 90},
            {"Laxmipur", 90}};

    graph["Laxmipur"] =
        {
            {"Bornali", 39},
            {"Rajpara", 90},
            {"CNB", 4},
            {"Citycenter", 48},
            {"Zero Point", 100}};

    graph["CNB"] =
        {
            {"Laxmipur", 4},
            {"Citycenter", 34}};

    graph["Citycenter"] =
        {
            {"Laxmipur", 48},
            {"CNB", 34},
            {"Zero Point", 30}};

    graph["Zero Point"] =
        {
            {"Laxmipur", 100},
            {"Citycenter", 30},
            {"Railgate", 77},
            {"Station", 90},
            {"Talaimari", 60}};

    graph["Railgate"] =
        {
            {"Sapura", 20},
            {"Bornali", 35},
            {"Zero Point", 77},
            {"Station", 24}};

    graph["Station"] =
        {
            {"Zero Point", 90},
            {"Railgate", 24},
            {"Vodra", 60}};

    graph["Vodra"] =
        {
            {"Khorkhori Bypass", 40},
            {"Station", 60},
            {"Padma Abashik", 12}};

    graph["Padma Abashik"] =
        {
            {"Vodra", 12},
            {"Talaimari", 25},
            {"Kazla", 33}};

    graph["Talaimari"] =
        {
            {"Zero Point", 60},
            {"Padma Abashik", 25},
            {"Kazla", 8}};

    graph["Kazla"] =
        {
            {"Khorkhori Bypass", 44},
            {"Padma Abashik", 33},
            {"Talaimari", 8},
            {"Binodpur", 30}};

    graph["Binodpur"] =
        {
            {"Kazla", 30}};

    map<string, string> restaurants =
        {
            {"Tripti Hotel", "Laxmipur"},
            {"Khadok Restaurant", "Zero Point"},
            {"Macao Restaurant", "Amchottor"},
            {"Kalai House Restaurant", "Talaimari"}};

    // Food menu for each restaurant (edit items/prices freely)
    FoodMenus foodMenus;

    foodMenus["Tripti Hotel"] =
        {
            {"Chicken Biryani", 180},
            {"Beef Tehari", 160},
            {"Mutton Rezala", 250}};

    foodMenus["Khadok Restaurant"] =
        {
            {"Kacchi Biryani", 220},
            {"Chicken Roast with Polao", 200},
            {"Beef Bhuna with Rice", 190}};

    foodMenus["Macao Restaurant"] =
        {
            {"Chicken Fried Rice", 170},
            {"Chowmein", 150},
            {"Chilli Chicken", 210}};

    foodMenus["Kalai House Restaurant"] =
        {
            {"Kalai Ruti with Beef", 120},
            {"Khichuri with Egg", 140},
            {"Fish Fry with Rice", 180}};

    map<string, time_t> deliveryManBusyUntil;

    deliveryManBusyUntil["Delivery Man 1"] = 0;
    deliveryManBusyUntil["Delivery Man 2"] = 0;
    deliveryManBusyUntil["Delivery Man 3"] = 0;

    clearScreen();

    while (true)
    {
        cout << "\n\n========== DELIVERY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Order food\n";
        cout << "2. Show delivery-man status\n";
        cout << "3. Book a delivery man\n";
        cout << "4. Show minimum delivery network\n";
        cout << "5. Show all locations\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";

        int menuChoice = readInt();

        clearScreen();

        if (menuChoice == 1)
        {
            orderFood(
                graph,
                locationMenu,
                restaurants,
                foodMenus,
                deliveryManBusyUntil);
        }
        else if (menuChoice == 2)
        {
            showDeliveryManStatus(deliveryManBusyUntil);
        }
        else if (menuChoice == 3)
        {
            bookDeliveryMan(deliveryManBusyUntil);
        }
        else if (menuChoice == 4)
        {
            primMST(graph);
        }
        else if (menuChoice == 5)
        {
            cout << "\n========== ALL LOCATIONS ==========\n";

            for (const auto &location : locationMenu)
            {
                cout << location.first
                     << ". "
                     << location.second
                     << endl;
            }
        }
        else if (menuChoice == 6)
        {
            cout << "\nThank you for using the system.\n";
            break;
        }
        else
        {
            cout << "\nInvalid menu choice.\n";
        }
    }



    return 0;
}

