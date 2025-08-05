# Minimal Cost Delivery Assignment using Kuhn-Munkres Algorithm

This project addresses the problem of assigning delivery agents to customer orders in a way that minimizes the total delivery cost. It utilizes the **Kuhn-Munkres Algorithm (Hungarian Algorithm)** to compute the optimal assignment between delivery drivers and orders based on a custom cost matrix.

## Overview

In many delivery and logistics systems, it's important to assign agents (e.g., drivers or delivery personnel) to tasks (e.g., food orders or parcel deliveries) in the most cost-efficient way. The cost may depend on travel time, waiting time, and delivery time. This project models this as a **weighted bipartite graph**, where:

- One set represents delivery drivers.
- The other set represents customer orders.
- The edge weight (cost) between each pair is calculated based on shortest path travel time, preparation/waiting time, and delivery time.

To solve this assignment problem, we apply the **Kuhn-Munkres Algorithm**, which is designed to find a **minimum cost perfect matching** in a bipartite graph.

## Kuhn-Munkres (Hungarian) Algorithm

The Kuhn-Munkres Algorithm is a combinatorial optimization algorithm used to solve the assignment problem in polynomial time. It operates on a square cost matrix and follows these main steps:

1. **Row and Column Reduction**: Subtract the minimum value in each row and column to simplify the matrix.
2. **Covering Zeros**: Use the minimum number of horizontal and vertical lines to cover all zeros in the matrix.
3. **Matrix Adjustment**: If fewer than N lines are used (N = size of matrix), adjust the matrix to create more zeros.
4. **Augmenting Paths**: Use alternating path techniques to improve the current assignment until an optimal match is found.

This implementation incorporates all of these steps manually, without relying on external libraries, and ensures correctness even when the number of delivery agents and orders do not match (by padding the cost matrix).

## Key Features

- C++ implementation from scratch using STL
- Input-driven graph creation for delivery routes
- Uses Dijkstra's Algorithm to compute shortest paths between delivery points
- Considers preparation time, waiting time, and travel time in cost calculation
- Supports cases where the number of orders exceeds the number of drivers (and vice versa)
- Gracefully handles unassigned orders due to shortage of delivery personnel

## Code Structure

- `addEdge()`: Adds bidirectional weighted edges between locations.
- `shortestPath()`: Dijkstra's algorithm to compute travel time.
- `hungarianAlgorithm()`: Computes the optimal driver-order assignment using Kuhn-Munkres.
- `main()`: Handles user input for drivers and orders, builds the graph, computes the cost matrix, and prints the assignment.

## Applications

- Food delivery platforms (Zomato, Swiggy, Uber Eats)
- Courier and logistics services
- Ride-sharing and taxi dispatch systems
- Task allocation systems in distributed environments

## How to Run

1. Compile the program:
   ```bash
   g++ delivery_system.cpp -o delivery_system
