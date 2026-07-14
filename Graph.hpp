#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include "json.hpp"


enum class GraphType {
  UNDIRECTED,
  DIRECTED,
  WEIGHTED,
  BIPARTITE,
  TREE,
  DAG, // Directed Acyclic Graph
  COMPLETE,
  CUSTOM
};

template <typename T> class Graph;

template <typename T>
std::ostream &operator<<(std::ostream &os, const Graph<T> &graph);

template <typename T> class Graph {
private:
  struct Edge {
    int to;
    T weight;
  };

  struct KruskalEdge {
    int from;
    int to;
    T weight;
    bool operator<(const KruskalEdge& other) const {
      return weight < other.weight;
    }
  };

  std::vector<std::vector<Edge>> adjList;
  int numVertices;
  GraphType graphType;
  bool isDirected;
  std::unordered_map<int, std::string> vertexLabels;

public:
  explicit Graph(int vertices, GraphType type = GraphType::CUSTOM);
  explicit Graph(const std::string &filename);

  // Basic graph operations
  void addEdge(int from, int to, T weight);
  void removeEdge(int from, int to);
  bool hasEdge(int from, int to) const;
  void setVertexLabel(int vertex, const std::string &label);
  std::string getVertexLabel(int vertex) const;
  int getNumVertices() const { return numVertices; }
  GraphType getGraphType() const { return graphType; }

  // Graph creation helpers
  static Graph<T> createUndirected(int vertices);
  static Graph<T> createDirected(int vertices);
  static Graph<T> createComplete(int vertices);
  static Graph<T> createBipartite(int leftVertices, int rightVertices);
  static Graph<T> createTree(int vertices);
  static Graph<T> createDAG(int vertices, int edges);

  // Algorithms
  std::vector<std::vector<T>> floydWarshall() const;
  std::vector<int> topologicalSort() const;

  // New algorithms
  std::vector<KruskalEdge> primMST() const;
  bool hasUndirectedCycle() const;
  std::vector<int> colorGraph(int maxColors = 0) const;

  // Visualization
  friend std::ostream &operator<< <>(std::ostream &os, const Graph &graph);
  void readGraphFromFile(const std::string &filename);
  std::string toDot() const;
  std::string toAdjacencyMatrix() const;

private:
  void readGraphFromJson(const std::string &filename);
};

#endif /* GRAPH_HPP */
