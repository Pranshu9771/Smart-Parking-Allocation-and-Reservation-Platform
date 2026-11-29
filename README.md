# Smart Parking Allocation and Reservation Platform

A C-based parking allocation and reservation system developed as part of the **Design and Analysis of Algorithms (CSEG3053)** course.

The project applies shortest-path routing, searching, divide-and-conquer sorting, and greedy scheduling to a simplified parking management problem.

## Key Features

- Nearest available parking recommendation
- Shortest-route calculation
- Parking ID search
- Time-based reservation
- Reservation conflict detection
- Reservation cancellation
- Compatible reservation scheduling
- Parking price sorting

## Algorithms

| Algorithm | Purpose | Complexity |
|-----------|---------|------------|
| Dijkstra | Shortest route to parking | O(V²) |
| Linear Search | Parking ID lookup | O(n) |
| Merge Sort | Sort parking by price | O(n log n) |
| Activity Selection | Compatible reservation scheduling | O(r²)* |

> *The greedy selection is O(r) after sorting. The current implementation uses a simple O(r²) finish-time sorting step.
