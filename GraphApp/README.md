# GraphApp - MFC Application for Graph Layer Analysis

## Overview
This is an MFC (Microsoft Foundation Classes) application that analyzes undirected graphs by computing vertex layers using BFS (Breadth-First Search) algorithm. The application uses STL containers and algorithms throughout its implementation.

## Features

### Core Requirements Met:
1. **STL Containers & Algorithms**: Uses `std::map`, `std::set`, `std::vector`, `std::queue`, `std::algorithm`
2. **No C-style Constructs**: Pure C++ with RAII, smart pointers concepts, exceptions
3. **MFC Interface**: Dialog-based GUI with controls for loading, computing, and saving
4. **Logging System**: Comprehensive logging to file with timestamps, levels, and messages
5. **Exception Handling**: Full try-catch blocks with user-friendly error messages

### Graph Algorithm:
- Loads undirected graph from file (adjacency list format)
- Computes vertex layers starting from a specified vertex:
  - Layer 0: Starting vertex
  - Layer 1: All vertices adjacent to layer 0
  - Layer 2: All unvisited vertices adjacent to layer 1
  - And so on...
- Outputs vertices grouped by layers

## Project Structure

```
GraphApp/
├── GraphApp.sln              # Visual Studio solution file
├── GraphApp/                 # Project directory
│   ├── GraphApp.h            # Main header with Logger, Graph, and Dialog classes
│   ├── GraphApp.cpp          # Application class implementation
│   ├── GraphAppDlg.h         # Dialog header
│   ├── GraphAppDlg.cpp       # Dialog implementation
│   ├── framework.h           # MFC framework includes
│   ├── targetver.h           # Windows target version
│   ├── pch.h                 # Precompiled header
│   ├── pch.cpp               # Precompiled header source
│   ├── Resource.h            # Resource identifiers
│   ├── GraphApp.rc           # Resource script
│   └── res/
│       └── GraphApp.rc2      # Additional resources
└── sample_graph.txt          # Sample input file
```

## Building the Application

### Requirements:
- Visual Studio 2022 (or compatible version)
- MFC libraries installed
- Windows SDK

### Build Steps:
1. Open `GraphApp.sln` in Visual Studio
2. Select configuration (Debug/Release) and platform (Win32/x64)
3. Build the solution (Ctrl+Shift+B)
4. Run the application (F5)

## Usage

1. **Load Graph**: Click "Load Graph" button and select a text file containing the graph
2. **Enter Start Vertex**: Type the starting vertex number in the input field
3. **Compute Layers**: Click "Compute Layers" to perform BFS layering
4. **Save Results**: Click "Save Layers" to export results to a file

### Input File Format:
```
vertex neighbor1 neighbor2 neighbor3 ...
```

Each line represents a vertex followed by its adjacent vertices. The graph is automatically treated as undirected.

Example:
```
1 2 3 4
2 1 5 6
3 1 7 8
```

### Output File Format:
```
Layer 0: 1
Layer 1: 2, 3, 4
Layer 2: 5, 6, 7, 8
...
```

## Logging

The application maintains a log file (`graph_app.log` by default) with entries in the format:
```
YYYY-MM-DD HH:MM:SS | LEVEL | Message
```

Log levels: INFO, WARNING, ERROR, DEBUG

## Error Handling

The application handles various error conditions:
- File not found or unreadable
- Invalid vertex numbers
- Empty input
- File write errors

All errors are logged and displayed to the user via message boxes.

## Technical Details

### STL Usage:
- `std::map<Vertex, std::set<Vertex>>` - Adjacency list representation
- `std::queue<std::pair<Vertex, int>>` - BFS queue with layer tracking
- `std::set<Vertex>` - Visited set for BFS
- `std::vector<Vertex>` - Vertex collections
- `std::sort`, `std::getline` - Standard algorithms

### C++ Features:
- Structured bindings (C++17)
- Range-based for loops
- Smart enum classes
- Exception handling with standard exceptions
- RAII for file handling
- const correctness

## License

Copyright (C) 2024
