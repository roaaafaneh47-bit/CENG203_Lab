#pragma once
#include <vector>

const int INF = 1000000000;

struct Edge
{
    int to;
    int weight;
};

struct PathResult
{
    std::vector<int> dist;
    std::vector<int> parent;
    std::vector<int> order;
    int pushes;
};

class WeightedGraph
{
private:
    int numVertices;
    int numEdges;
    bool directed;
    std::vector<std::vector<Edge>> adjList;

    PathResult emptyResult() const;

public:
    WeightedGraph(int vertices, bool isDirected);

    bool addEdge(int source, int destination, int weight);
    bool getWeight(int source, int destination, int& weight) const;

    int vertexCount() const;
    int edgeCount() const;
    void display() const;

    PathResult bfs(int source) const;

    std::vector<int> pathTo(const PathResult& result,
        int destination) const;

    int countComponents() const;

    int pathCost(const std::vector<int>& path) const;

    PathResult dijkstra(int source, int stopAt = -1) const;

    bool hasNegativeWeight() const;
};