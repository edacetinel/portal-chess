#include "Graph.hpp"
#include <ctime> // For std::time
#include <iomanip>
#include <limits>
#include <set>

// Try multiple possible paths for json.hpp
#if __has_include(<nlohmann/json.hpp>)
#include <nlohmann/json.hpp>
#elif __has_include("../../deps/nlohmann/json.hpp")
#include "../../deps/nlohmann/json.hpp"
#endif

// Constructor for creating an empty graph
template <typename T>
Graph<T>::Graph(int vertices, GraphType type)
    : numVertices(vertices), graphType(type) {
  adjList.resize(numVertices);
  isDirected = (type == GraphType::DIRECTED || type == GraphType::DAG);
}

// Constructor for loading a graph from file
template <typename T> Graph<T>::Graph(const std::string &filename) {
  readGraphFromJson(filename);
}

// Add edge between vertices
template <typename T> void Graph<T>::addEdge(int from, int to, T weight) {
  if (from < 0 || from >= numVertices || to < 0 || to >= numVertices) {
    throw std::out_of_range("Vertex index out of range");
  }

  // Check if edge already exists
  for (const auto &edge : adjList[from]) {
    if (edge.to == to) {
      // Silently return if edge already exists
      return;
    }
  }

  adjList[from].push_back({to, weight});

  // For undirected graphs, add reverse edge
  if (!isDirected) {
    for (const auto &edge : adjList[to]) {
      if (edge.to == from) {
        // Reverse edge already exists, do nothing
        return;
      }
    }
    adjList[to].push_back({from, weight});
  }
}

// Remove edge between vertices
template <typename T> void Graph<T>::removeEdge(int from, int to) {
  if (from < 0 || from >= numVertices || to < 0 || to >= numVertices) {
    throw std::out_of_range("Vertex index out of range");
  }

  // Remove edge from -> to
  auto &fromList = adjList[from];
  fromList.erase(std::remove_if(fromList.begin(), fromList.end(),
                                [to](const Edge &e) { return e.to == to; }),
                 fromList.end());

  // For undirected graphs, remove the reverse edge
  if (!isDirected) {
    auto &toList = adjList[to];
    toList.erase(std::remove_if(toList.begin(), toList.end(),
                                [from](const Edge &e) { return e.to == from; }),
                 toList.end());
  }
}

// Check if edge exists
template <typename T> bool Graph<T>::hasEdge(int from, int to) const {
  if (from < 0 || from >= numVertices || to < 0 || to >= numVertices) {
    throw std::out_of_range("Vertex index out of range");
  }

  for (const auto &edge : adjList[from]) {
    if (edge.to == to)
      return true;
  }
  return false;
}

// Set vertex label
template <typename T>
void Graph<T>::setVertexLabel(int vertex, const std::string &label) {
  if (vertex < 0 || vertex >= numVertices) {
    throw std::out_of_range("Vertex index out of range");
  }
  vertexLabels[vertex] = label;
}

// Get vertex label
template <typename T> std::string Graph<T>::getVertexLabel(int vertex) const {
  if (vertex < 0 || vertex >= numVertices) {
    throw std::out_of_range("Vertex index out of range");
  }

  auto it = vertexLabels.find(vertex);
  if (it != vertexLabels.end()) {
    return it->second;
  }
  return std::to_string(vertex); // Default to vertex number as string
}

/**
 * The function overloads the << operator to print the adjacency list
 * representation of a graph.
 *
 * @return a reference to the `std::ostream` object `os`.
 */
template <typename T>
std::ostream &operator<<(std::ostream &os, const Graph<T> &graph) {
  os << "Graph Type: ";
  switch (graph.graphType) {
  case GraphType::UNDIRECTED:
    os << "Undirected";
    break;
  case GraphType::DIRECTED:
    os << "Directed";
    break;
  case GraphType::WEIGHTED:
    os << "Weighted";
    break;
  case GraphType::BIPARTITE:
    os << "Bipartite";
    break;
  case GraphType::TREE:
    os << "Tree";
    break;
  case GraphType::DAG:
    os << "Directed Acyclic Graph (DAG)";
    break;
  case GraphType::COMPLETE:
    os << "Complete";
    break;
  case GraphType::CUSTOM:
    os << "Custom";
    break;
  }
  os << " with " << graph.numVertices << " vertices\n";

  os << "Adjacency List Representation:\n";
  for (int i = 0; i < graph.numVertices; ++i) {
    os << "Vertex " << graph.getVertexLabel(i) << " connects to: ";
    for (const auto &edge : graph.adjList[i]) {
      os << "[" << graph.getVertexLabel(edge.to) << " (weight: " << edge.weight
         << ")] ";
    }
    if (graph.adjList[i].empty()) {
      os << "No connections";
    }
    os << "\n";
  }
  return os;
}

/**
 * The function reads a graph from a file and populates the adjacency list with
 * the graph data.
 *
 * @param filename The filename parameter is a string that represents the name
 * of the file from which the graph data will be read.
 */
template <typename T>
void Graph<T>::readGraphFromJson(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Could not open file: " + filename);
  }

  nlohmann::json json;
  file >> json;

  numVertices = json["vertices"];
  adjList.resize(numVertices);

  // Default to undirected unless specified
  isDirected = json.contains("directed") ? json["directed"].get<bool>() : false;

  // Read vertex labels if available
  if (json.contains("vertexLabels")) {
    for (auto it = json["vertexLabels"].items().begin(); it != json["vertexLabels"].items().end(); ++it) {
      int vertex = std::stoi(it.key());
      std::string label = it.value();
      setVertexLabel(vertex, label);
    }    
  }
  // Also check for "labels" field as an alternative
  else if (json.contains("labels")) {
    for (auto it = json["labels"].items().begin(); it != json["labels"].items().end(); ++it) {
      int vertex = std::stoi(it.key());
      std::string label = it.value();
      setVertexLabel(vertex, label);
    }    
  }

  for (const auto &edge : json["edges"]) {
    int from = edge["from"];
    int to = edge["to"];
    T weight = edge.contains("weight") ? edge["weight"].get<T>() : 1;
    addEdge(from, to, weight);
  }

  // Determine graph type
  if (json.contains("type")) {
    std::string type = json["type"];
    if (type == "undirected")
      graphType = GraphType::UNDIRECTED;
    else if (type == "directed")
      graphType = GraphType::DIRECTED;
    else if (type == "weighted")
      graphType = GraphType::WEIGHTED;
    else if (type == "bipartite")
      graphType = GraphType::BIPARTITE;
    else if (type == "tree")
      graphType = GraphType::TREE;
    else if (type == "dag")
      graphType = GraphType::DAG;
    else if (type == "complete")
      graphType = GraphType::COMPLETE;
    else
      graphType = GraphType::CUSTOM;
  } else {
    // Default
    graphType = isDirected ? GraphType::DIRECTED : GraphType::UNDIRECTED;
  }
}

template <typename T> std::string Graph<T>::toDot() const {
  std::ostringstream dot;

  if (isDirected) {
    dot << "digraph G {\n";
  } else {
    dot << "graph G {\n";
  }

  // Add node style based on graph type
  dot << "  // Graph visualization settings\n";
  switch (graphType) {
  case GraphType::BIPARTITE:
    dot << "  node [colorscheme=paired12]\n";
    break;
  case GraphType::TREE:
    dot << "  node [shape=circle, style=filled, color=lightblue]\n";
    break;
  case GraphType::DAG:
    dot << "  node [shape=box, style=filled, color=lightgreen]\n";
    break;
  default:
    dot << "  node [shape=circle]\n";
  }

  // Add nodes with their labels
  for (int i = 0; i < numVertices; ++i) {
    // Get the actual label for the vertex
    std::string label = getVertexLabel(i);

    // Use the label as both the node ID and display label for Graphviz
    // Escape any special characters in the label for use as a node ID
    std::string escapedLabel = label;
    for (size_t pos = 0; pos < escapedLabel.length(); ++pos) {
      if (!std::isalnum(escapedLabel[pos])) {
        escapedLabel[pos] = '_';
      }
    }

    // Use the label as the node ID
    dot << "  \"" << escapedLabel << "\" [label=\"" << label << "\"];\n";
  }

  // Add edges
  for (int i = 0; i < numVertices; ++i) {
    for (const auto &edge : adjList[i]) {
      // For undirected graphs, only add each edge once
      if (!isDirected && i > edge.to)
        continue;

      std::string connector = isDirected ? " -> " : " -- ";

      // Get the labels for both vertices
      std::string fromLabel = getVertexLabel(i);
      std::string toLabel = getVertexLabel(edge.to);

      // Escape any special characters
      for (size_t pos = 0; pos < fromLabel.length(); ++pos) {
        if (!std::isalnum(fromLabel[pos])) {
          fromLabel[pos] = '_';
        }
      }

      for (size_t pos = 0; pos < toLabel.length(); ++pos) {
        if (!std::isalnum(toLabel[pos])) {
          toLabel[pos] = '_';
        }
      }

      // Connect using the vertex labels
      dot << "  \"" << fromLabel << "\"" << connector << "\"" << toLabel << "\"";

      // Add edge weights
      dot << " [label=\"" << edge.weight << "\"];\n";
    }
  }

  dot << "}\n";
  return dot.str();
}

// Generate adjacency matrix representation
template <typename T> std::string Graph<T>::toAdjacencyMatrix() const {
  std::ostringstream matrix;
  matrix << "Adjacency Matrix:\n";

  // Find the width needed for each cell
  int cellWidth = 1;
  for (int i = 0; i < numVertices; ++i) {
    for (const auto &edge : adjList[i]) {
      int weightWidth = std::to_string(edge.weight).length();
      cellWidth = std::max(cellWidth, weightWidth);
    }
  }
  cellWidth += 1; // Add some padding

  // Print column headers
  matrix << std::setw(cellWidth) << " ";
  for (int j = 0; j < numVertices; ++j) {
    matrix << std::setw(cellWidth) << j;
  }
  matrix << "\n";

  // Print rows
  for (int i = 0; i < numVertices; ++i) {
    matrix << std::setw(cellWidth) << i;

    // Initialize row with zeros or infinity
    std::vector<T> row(numVertices, 0);
    for (int j = 0; j < numVertices; ++j) {
      if (i != j) { // No self loops
        row[j] = std::numeric_limits<T>::max();
      }
    }

    // Fill in actual edge weights
    for (const auto &edge : adjList[i]) {
      row[edge.to] = edge.weight;
    }

    // Print the row
    for (int j = 0; j < numVertices; ++j) {
      if (row[j] == std::numeric_limits<T>::max()) {
        matrix << std::setw(cellWidth) << "-"; // Replace infinity with a dash
      } else {
        matrix << std::setw(cellWidth) << row[j];
      }
    }
    matrix << "\n";
  }

  return matrix.str();
}

// Create an undirected graph
template <typename T> Graph<T> Graph<T>::createUndirected(int vertices) {
  return Graph<T>(vertices, GraphType::UNDIRECTED);
}

// Create a directed graph
template <typename T> Graph<T> Graph<T>::createDirected(int vertices) {
  return Graph<T>(vertices, GraphType::DIRECTED);
}

// Create a complete graph (all vertices connected to all others)
template <typename T> Graph<T> Graph<T>::createComplete(int vertices) {
  Graph<T> graph(vertices, GraphType::COMPLETE);

  // For undirected graphs, we only need to add edges in one direction
  // as addEdge automatically adds the reverse edge
  for (int i = 0; i < vertices; ++i) {
    for (int j = i + 1; j < vertices; ++j) {
      graph.addEdge(i, j, 1);
    }
  }

  return graph;
}

// Create a bipartite graph
template <typename T>
Graph<T> Graph<T>::createBipartite(int leftVertices, int rightVertices) {
  int totalVertices = leftVertices + rightVertices;
  Graph<T> graph(totalVertices, GraphType::BIPARTITE);

  // Label the left and right partition nodes
  for (int i = 0; i < leftVertices; i++) {
    graph.setVertexLabel(i, "L" + std::to_string(i));
  }

  for (int i = 0; i < rightVertices; i++) {
    graph.setVertexLabel(leftVertices + i, "R" + std::to_string(i));
  }

  // For a simple example, connect each left vertex to all right vertices
  for (int i = 0; i < leftVertices; ++i) {
    for (int j = leftVertices; j < totalVertices; ++j) {
      // Connect with 50% probability to create a sparse example
      if ((i + j) % 2 == 0) {
        graph.addEdge(i, j, 1);
      }
    }
  }

  return graph;
}

// Create a tree graph
template <typename T> Graph<T> Graph<T>::createTree(int vertices) {
  Graph<T> graph(vertices, GraphType::TREE);

  if (vertices <= 1)
    return graph;

  // For a basic example, create a balanced tree where each node i
  // has children 2i+1 and 2i+2 if they are within range
  for (int i = 0; i < vertices; ++i) {
    int leftChild = 2 * i + 1;
    int rightChild = 2 * i + 2;

    if (leftChild < vertices) {
      graph.addEdge(i, leftChild, 1);
    }

    if (rightChild < vertices) {
      graph.addEdge(i, rightChild, 1);
    }
  }

  return graph;
}

// Create a Directed Acyclic Graph (DAG)
template <typename T> Graph<T> Graph<T>::createDAG(int vertices, int edges) {
  if (edges > vertices * (vertices - 1) / 2) {
    throw std::invalid_argument("Too many edges for DAG");
  }

  // Seed the random number generator
  std::srand(static_cast<unsigned int>(std::time(nullptr)));

  Graph<T> graph(vertices, GraphType::DAG);

  // For a simple DAG, create edges going only from lower to higher indices
  // to ensure acyclicity, but make it look more interesting than a straight
  // line
  std::set<std::pair<int, int>> addedEdges;
  int edgesAdded = 0;

  // First create a path to ensure connectivity
  for (int i = 0; i < vertices - 1; i++) {
    graph.addEdge(i, i + 1, 1);
    addedEdges.insert({i, i + 1});
    edgesAdded++;
  }

  // Add remaining edges
  int maxAttempts =
      vertices * vertices; // Limit attempts to prevent infinite loops
  int attempts = 0;

  while (edgesAdded < edges && edgesAdded < vertices * (vertices - 1) / 2 &&
         attempts < maxAttempts) {
    // Pick randomly but ensure acyclicity by keeping from < to
    int from = std::rand() % (vertices - 1);

    // Make sure there's room for 'to' to be greater than 'from'
    if (from < vertices - 1) {
      int to = from + 1 + std::rand() % (vertices - from - 1);

      if (addedEdges.find({from, to}) == addedEdges.end()) {
        graph.addEdge(from, to, 1);
        addedEdges.insert({from, to});
        edgesAdded++;
      }
    }

    attempts++;
  }

  return graph;
}

// Explicit template instantiation
template class Graph<int>;
template class Graph<double>;
template std::ostream &operator<<(std::ostream &os, const Graph<int> &graph);
