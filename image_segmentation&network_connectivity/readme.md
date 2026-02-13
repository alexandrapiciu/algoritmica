1. Network Connectivity Checker

This program is designed to determine whether all devices in a network are connected. It reads in a list of direct connections between devices and checks if there exists a path between every pair of devices.

Usage

Input: The program expects input in the following format:
The first line contains an integer N (1 ≤ N ≤ 100), representing the total number of devices in the network.
The next N lines contain two integers u and v (1 ≤ u, v ≤ N, u != v), representing a direct connection between device u and device v.
!!The input stops when you write 0 and it gives you an error if the node you wrote is not valid.

Output: The program outputs a boolean value:
true if all devices in the network are connected.
false otherwise.

Implementetion

The program utilizes a depth-first search (DFS) algorithm to explore all connected devices from a starting node.
It maintains an adjacency matrix a[][] to represent the connections between devices.
The parcurgere() function performs the DFS traversal, marking visited devices in the visited[] array.
After the DFS, it checks if all devices have been visited. If any device remains unvisited, it implies that the graph is not connected.

Complexity Analysis

Constructing the adjacency matrix takes O(N^2) time.
Performing DFS traversal takes O(N^2) time.
Overall, the time complexity of the solution is O(N^2).


3. Image segmentation

This C++ program implements an image segmentation algorithm using graph theory concepts. Given an initial matrix representing pixel brightness in an image, the program identifies segments within the image by analyzing the connectivity between adjacent pixels.

The algorithm utilizes a graph representation with nodes representing pixels and edges representing connectivity between adjacent pixels based on a predefined threshold for brightness difference.

Usage

Input: The program expects input in the following format:
The initial brightness matrix of size 6x6, where each element represents the brightness of a pixel in the range [0, 255].

Output: The program outputs a new image matrix representing the segmented image, where segments with high connectivity are identified.

Implementation

The program constructs an adjacency matrix to represent connectivity between pixels.
It creates a residual graph based on the difference in brightness between adjacent pixels.
After finding the minimum flow, the nodes with a bigger value than it will be disconnected.
Utilizing depth-first search (DFS), it identifies the remaining nodes.
In the end, we display the new image stored in matrix n.
