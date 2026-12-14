// City Route Planner - menu-driven console UI over the RoutePlanner
// graph class. Distances in the sample network are approximate road
// distances between major Pakistani cities.

#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "RoutePlanner.h"

namespace {

std::string trim(const std::string& text) {
    std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::string readText(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        value = trim(value);
        if (!value.empty()) return value;
        std::cout << "  Input cannot be empty. Please try again.\n";
    }
}

int readInt(const std::string& prompt, int minimum, int maximum) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minimum && value <= maximum) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "  Please enter a number between " << minimum << " and "
                  << maximum << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void printPath(const std::vector<std::string>& path) {
    for (std::size_t i = 0; i < path.size(); ++i) {
        if (i > 0) std::cout << " -> ";
        std::cout << path[i];
    }
    std::cout << '\n';
}

bool readKnownCity(const RoutePlanner& planner, const std::string& prompt,
                   std::string& cityOut) {
    cityOut = readText(prompt);
    if (!planner.hasCity(cityOut)) {
        std::cout << "  Unknown city \"" << cityOut
                  << "\". Use option 1 to see the network, or option 5 to "
                     "add it.\n";
        return false;
    }
    return true;
}

void printMenu() {
    std::cout << "\n==========================================\n"
              << "        CITY ROUTE PLANNER\n"
              << "==========================================\n"
              << "1. Display road network\n"
              << "2. Shortest route by distance (Dijkstra)\n"
              << "3. Route with fewest stops (BFS)\n"
              << "4. Explore reachable cities (DFS)\n"
              << "5. Add a city\n"
              << "6. Add / update a road\n"
              << "7. Reload sample network\n"
              << "0. Exit\n"
              << "------------------------------------------\n";
}

}  // namespace

int main() {
    RoutePlanner planner;
    planner.loadSampleNetwork();

    std::cout << "Welcome to the City Route Planner.\n"
              << "Loaded a sample network of " << planner.cityCount()
              << " Pakistani cities and " << planner.roadCount()
              << " roads.\n";

    int choice;
    do {
        printMenu();
        choice = readInt("Enter your choice: ", 0, 7);

        switch (choice) {
            case 1:
                planner.displayNetwork();
                break;
            case 2: {
                std::string from, to;
                if (!readKnownCity(planner, "\nFrom city: ", from)) break;
                if (!readKnownCity(planner, "To city: ", to)) break;
                auto [distance, path] = planner.shortestRoute(from, to);
                if (distance == -1) {
                    std::cout << "\nNo route exists between " << from
                              << " and " << to << ".\n";
                } else {
                    std::cout << "\nShortest route (" << distance << " km):\n  ";
                    printPath(path);
                }
                break;
            }
            case 3: {
                std::string from, to;
                if (!readKnownCity(planner, "\nFrom city: ", from)) break;
                if (!readKnownCity(planner, "To city: ", to)) break;
                std::vector<std::string> path =
                    planner.fewestStopsRoute(from, to);
                if (path.empty()) {
                    std::cout << "\nNo route exists between " << from
                              << " and " << to << ".\n";
                } else {
                    std::cout << "\nFewest-stops route (" << path.size() - 1
                              << " road(s)):\n  ";
                    printPath(path);
                }
                break;
            }
            case 4: {
                std::string start;
                if (!readKnownCity(planner, "\nStart city: ", start)) break;
                std::vector<std::string> order = planner.exploreFrom(start);
                std::cout << "\nReachable from " << start << " ("
                          << order.size() << " cities, DFS order):\n  ";
                printPath(order);
                break;
            }
            case 5: {
                std::string name = readText("\nNew city name: ");
                std::cout << (planner.addCity(name)
                                  ? "City added. Now connect it with "
                                    "option 6.\n"
                                  : "That city already exists.\n");
                break;
            }
            case 6: {
                std::string from, to;
                if (!readKnownCity(planner, "\nFrom city: ", from)) break;
                if (!readKnownCity(planner, "To city: ", to)) break;
                int distance =
                    readInt("Distance in km: ", 1, 10000);
                std::cout << (planner.addRoad(from, to, distance)
                                  ? "Road saved.\n"
                                  : "Could not save that road (same city "
                                    "twice?).\n");
                break;
            }
            case 7:
                planner.loadSampleNetwork();
                std::cout << "\nSample network reloaded.\n";
                break;
            case 0:
                std::cout << "\nSafe travels!\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
