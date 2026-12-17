# KD-Tree Implementation

## Overview

This project implements a two-dimensional KD-Tree (k-dimensional tree) in C++. A KD-Tree is a spatial data structure used to organize points in a multidimensional space and support efficient search operations.

The implementation alternates between the X and Y coordinates when splitting the space at each tree level.

## Technologies

- C++
- Standard Library
- Recursion
- Dynamic memory allocation
- Binary tree data structures

## Data Structure

The implementation uses two main components:

- **Node** — stores a 2D point as a pair of `double` coordinates and pointers to its left and right children.
- **KDTree** — manages the root node and provides methods for inserting, deleting, displaying, and searching for points.

The splitting axis alternates with tree depth:
- Even depths — X coordinate.
- Odd depths — Y coordinate.

Points with smaller values along the current splitting axis are placed in the left subtree; the remaining points are placed in the right subtree.

## Implemented Operations

- **Insertion** — adds a point to the tree according to the alternating coordinate-based splitting rules.
- **Deletion** — removes a point while preserving the KD-Tree structure.
- **Nearest neighbor search** — finds the closest stored point to a given query point using Euclidean distance and recursive branch exploration.
- **Tree visualization** — displays the tree hierarchy, including node coordinates, depth, and splitting axis.

## Additional Features

- Support for two-dimensional points with floating-point coordinates.
- Recursive implementation of core tree operations.
- Search pruning based on the distance to the splitting plane.
- Interactive console menu for testing the operations.

## Project Structure

```text
kd-tree-implementation/
├── main.cpp
└── README.md
```

## Running the Project

The source code uses Windows-specific console functions for setting the input and output encoding.

To compile with MinGW on Windows:

```bash
g++ main.cpp -o kd_tree.exe
```

Run the executable:

```bash
kd_tree.exe
```

The program provides a menu for inserting and deleting points, displaying the tree, and searching for the nearest neighbor.

## Academic Context

This project was developed as Laboratory Work No. 3 for the **Discrete Structures** course.

**Topic:** Geometric Data Structures (KD-Tree)

**Author:** Tetiana Matviichuk  
**Group:** PT-23-1
