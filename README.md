# City Route Planner — C++ Graph Project

A console application that models a road network as a **weighted graph**
and answers real routing questions with three classic graph algorithms.
It comes loaded with a sample network of 10 Pakistani cities
(Karachi, Hyderabad, Sukkur, Multan, Faisalabad, Lahore, Islamabad,
Rawalpindi, Peshawar, Quetta) and approximate road distances, and you
can add your own cities and roads at runtime.

## Features

- **Shortest route by distance** using **Dijkstra's algorithm**
  (binary-heap priority queue), with the full city-by-city path
- **Route with the fewest stops** using **breadth-first search (BFS)**
- **Explore reachable cities** using **depth-first search (DFS)**
- Display the whole road network with distances
- Add new cities and add/update roads interactively
- Case-insensitive city names (`karachi`, `Karachi`, `KARACHI` all work)
- Input validation with helpful error messages

## How the algorithms work

**Dijkstra's algorithm** finds the cheapest route when every road has a
positive distance. It keeps the best-known distance to each city and
repeatedly finalises the unvisited city with the smallest distance —
safe, because any alternative route to it would have to be at least as
long. A min-heap makes each step efficient, and parent pointers let us
reconstruct the actual route, not just its length.

**BFS** ignores distances and explores in rings of increasing hop
count, so the first time it reaches the destination it has used the
fewest possible roads — useful when stops matter more than kilometres.

**DFS** follows one road as far as it goes before backtracking, which
lists every city reachable from a starting point.

| Algorithm | Question it answers | Time complexity |
| --- | --- | --- |
| Dijkstra | Shortest distance | O((V + E) log V) |
| BFS | Fewest stops | O(V + E) |
| DFS | Reachable cities | O(V + E) |

The graph is stored as an **adjacency list**, so memory use is O(V + E)
and neighbour lookups only touch roads that actually exist.

## Build and run

```bash
make
./route_planner
```

Or manually:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -o route_planner src/main.cpp src/RoutePlanner.cpp
./route_planner
```

## Example session

```text
Welcome to the City Route Planner.
Loaded a sample network of 10 Pakistani cities and 16 roads.

==========================================
        CITY ROUTE PLANNER
==========================================
1. Display road network
2. Shortest route by distance (Dijkstra)
...
Enter your choice: 2

From city: Karachi
To city: Islamabad

Shortest route (1410 km):
  Karachi -> Sukkur -> Multan -> Faisalabad -> Islamabad
```

Notice the planner prefers the Sukkur–Multan–Faisalabad corridor over
the more obvious route through Lahore, because the total distance is
shorter — exactly the kind of decision Dijkstra's algorithm is for.

## Project structure

```text
.
├── include/
│   └── RoutePlanner.h   # graph class interface
├── src/
│   ├── RoutePlanner.cpp # Dijkstra / BFS / DFS + sample network
│   └── main.cpp         # menu UI + input validation
├── Makefile
└── README.md
```

## Possible extensions

- Load/save the network from a file
- A* search with straight-line distance heuristics
- Multiple criteria (distance vs. travel time vs. toll cost)

## Author

Muhammad Saad Afzal — [github.com/muhammadsaadafzal1-code](https://github.com/muhammadsaadafzal1-code)
