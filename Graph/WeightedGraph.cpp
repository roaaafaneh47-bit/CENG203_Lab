#include "WeightedGraph.h"
#include <iostream>
#include <iomanip>
#include <queue>
#include <functional>
#include <algorithm>
using namespace std;

WeightedGraph::WeightedGraph(int vertices, bool isDirected)
{
    numVertices = vertices;
    numEdges = 0;
    directed = isDirected;
    adjList.resize(vertices);
}

PathResult WeightedGraph::bfs(int source) const
{
    PathResult result = emptyResult();

    if (source < 0 || source >= numVertices)
        return result;

    queue<int> q;

    result.dist[source] = 0;
    q.push(source);
    result.pushes++;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        result.order.push_back(u);

        for (const Edge& e : adjList[u]) {
            int v = e.to;

            if (result.dist[v] == INF) {
                result.dist[v] = result.dist[u] + 1;
                result.parent[v] = u;
                q.push(v);
                result.pushes++;
            }
        }
    }

    return result;
}

vector<int> WeightedGraph::pathTo(
    const PathResult& result, int destination) const
{
    vector<int> path;

    if (destination < 0 || destination >= numVertices)
        return path;

    if (result.dist[destination] == INF)
        return path;

    int v = destination;

    while (v != -1) {
        path.push_back(v);
        v = result.parent[v];
    }

    reverse(path.begin(), path.end());

    return path;
}

int WeightedGraph::countComponents() const
{
    vector<bool> seen(numVertices, false);
    int count = 0;

    for (int v = 0; v < numVertices; v++) {
        if (!seen[v]) {
            count++;

            PathResult result = bfs(v);

            for (int u : result.order)
                seen[u] = true;
        }
    }

    return count;
}

int WeightedGraph::pathCost(const vector<int>& path) const
{
    if (path.empty())
        return INF;

    int cost = 0;

    for (int i = 0; i + 1 < (int)path.size(); i++) {
        int weight = 0;

        if (!getWeight(path[i], path[i + 1], weight))
            return INF;

        cost += weight;
    }

    return cost;
}

typedef pair<int, int> Entry;

PathResult WeightedGraph::dijkstra(int source, int stopAt) const
{
    PathResult result = emptyResult();

    if (source < 0 || source >= numVertices)
        return result;

    priority_queue<Entry, vector<Entry>, greater<Entry>> heap;

    vector<bool> finished(numVertices, false);

    result.dist[source] = 0;
    heap.push(Entry(0, source));
    result.pushes++;

    while (!heap.empty()) {
        int u = heap.top().second;
        heap.pop();

        if (finished[u])
            continue;

        finished[u] = true;
        result.order.push_back(u);

        if (u == stopAt)
            break;

        for (const Edge& e : adjList[u]) {
            int v = e.to;
            int viaU = result.dist[u] + e.weight;

            if (!finished[v] && viaU < result.dist[v]) {
                result.dist[v] = viaU;
                result.parent[v] = u;

                heap.push(Entry(viaU, v));
                result.pushes++;
            }
        }
    }

    return result;
}

bool WeightedGraph::hasNegativeWeight() const
{
    for (const auto& edges : adjList)
        for (const Edge& e : edges)
            if (e.weight < 0)
                return true;

    return false;
}

bool WeightedGraph::addEdge(int source, int destination, int weight)
{
    if (source < 0 || source >= numVertices ||
        destination < 0 || destination >= numVertices)
        return false;

    if (source == destination)
        return false;

    int old = 0;

    if (getWeight(source, destination, old))
        return false;

    adjList[source].push_back({ destination, weight });

    if (!directed)
        adjList[destination].push_back({ source, weight });

    numEdges++;

    return true;
}

bool WeightedGraph::getWeight(int source, int destination,
    int& weight) const
{
    if (source < 0 || source >= numVertices)
        return false;

    for (const Edge& e : adjList[source]) {
        if (e.to == destination) {
            weight = e.weight;
            return true;
        }
    }

    return false;
}

int WeightedGraph::vertexCount() const
{
    return numVertices;
}

int WeightedGraph::edgeCount() const
{
    return numEdges;
}

void WeightedGraph::display() const
{
    for (int u = 0; u < numVertices; u++) {
        cout << setw(4) << u << ":";

        for (const Edge& e : adjList[u])
            cout << " " << e.to << "(" << e.weight << ")";

        cout << endl;
    }
}

PathResult WeightedGraph::emptyResult() const
{
    PathResult result;

    result.dist.assign(numVertices, INF);
    result.parent.assign(numVertices, -1);
    result.pushes = 0;

    return result;
}