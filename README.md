# Network Simulator

A C++ software tool designed for modeling, visualizing, and analyzing the operation of computer networks. The project allows users to create network topologies, calculate optimal routes (using Dijkstra's algorithm), and compare different switching methods (Virtual Circuits vs. Datagram switching). 

The graphical visualization is implemented using the Raylib library.

## Core Features

### 1. Topology Modeling
* Represents the network as a graph consisting of nodes and communication links.
* Supports both full-duplex and half-duplex communication channels.
* Takes into account channel bandwidth, error probability, and weight coefficients (delays).
* Allows for random network generation as well as manual configuration.

### 2. Routing
* **By Metric (Weight):** Finds the shortest path based on link weights using Dijkstra's algorithm.
* **By Hop Count:** Finds the path with the minimum number of transit nodes.
* Provides real-time visual representation of the established routes within the GUI.

### 3. Data Transmission Simulation
Compares two primary network switching paradigms:
* **Virtual Circuit (TCP-like):** Ensures guaranteed delivery, connection establishment, and retransmission of lost packets.
* **Datagram (UDP-like):** Handles independent packet transmission, demonstrating potential data loss upon encountering channel errors.

### 4. Testing and Analytics
A built-in `NetworkTests` module conducts a series of automated benchmarks to evaluate:
* The impact of total message size on transmission efficiency.
* The impact of packet size (MTU) on protocol overhead.
* The impact of channel error probability on packet loss and the necessity of retransmissions.
* The calculation of the Effective Rate and network Overhead.

## Tech Stack & Architecture

* **Language:** C++ (C++17/20)
* **Graphics / UI:** Raylib
* **Algorithms:** Dijkstra's Algorithm, Graph Theory implementations
* **Build System:** CMake