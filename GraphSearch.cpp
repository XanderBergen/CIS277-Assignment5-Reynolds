#include "GraphSearch.h"

#include <algorithm>
#include <queue>

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges)
{
    // Create a neighbor list for every vertex, even isolated vertices.
    Graph graph(vertexCount);

    // Each walkway can be traveled in both directions.
    for (const auto& [from, to] : edges)
    {
        graph[from].push_back(to);
        graph[to].push_back(from);
    }

    // Sort each list and remove repeated neighbors.
    for (auto& neighbors : graph)
    {
        std::sort(neighbors.begin(), neighbors.end());
        neighbors.erase(std::unique(neighbors.begin(), neighbors.end()),
            neighbors.end());
    }

    return graph;
}

std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal)
{
    if (start == goal)
    {
        return { start };
    }

    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> parent(graph.size());
    std::queue<Vertex> frontier;

    visited[start] = true;
    frontier.push(start);

    while (!frontier.empty())
    {
        Vertex current = frontier.front();
        frontier.pop();

        if (current == goal)
        {
            // Follow the parent links from the goal back to the start.
            std::vector<Vertex> path;
            for (Vertex vertex = goal; vertex != start; vertex = parent[vertex])
            {
                path.push_back(vertex);
            }
            path.push_back(start);

            // Reverse the path to put it in travel order.
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (Vertex neighbor : graph[current])
        {
            if (!visited[neighbor])
            {
                // Mark and record the parent on first discovery.
                visited[neighbor] = true;
                parent[neighbor] = current;
                frontier.push(neighbor);
            }
        }
    }

    // The queue is empty and the goal was never reached.
    return {};
}

namespace
{
    // Recursive helper used only in this source file.
    void dfsVisit(const Graph& graph, Vertex current,
        std::vector<bool>& visited, std::vector<Vertex>& order)
    {
        visited[current] = true;
        order.push_back(current);

        // Neighbors are already sorted by buildGraph.
        for (Vertex neighbor : graph[current])
        {
            if (!visited[neighbor])
            {
                dfsVisit(graph, neighbor, visited, order);
            }
        }
        // When no unseen neighbors remain, return to the calling vertex.
    }
}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start)
{
    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> order;

    dfsVisit(graph, start, visited, order);
    return order;
}
