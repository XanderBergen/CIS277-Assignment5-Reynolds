#include "GraphSearch.h"

#include <algorithm>
#include <iostream>

namespace
{
    // Convert a campus vertex ID (0-5) into its building letter.
    char buildingLetter(Vertex vertex)
    {
        return "ABCDEF"[vertex];
    }

    // Print a sequence of buildings with the requested separator.
    void printBuildings(const std::vector<Vertex>& vertices, const char* separator)
    {
        for (std::size_t i = 0; i < vertices.size(); ++i)
        {
            if (i != 0)
            {
                std::cout << separator;
            }
            std::cout << buildingLetter(vertices[i]);
        }
    }

    // Remove a walkway regardless of the direction in which it was listed.
    std::vector<Edge> closeWalkway(std::vector<Edge> edges, Vertex a, Vertex b)
    {
        std::erase_if(edges, [a, b](const Edge& edge)
            {
                return edge == Edge{ a, b } || edge == Edge{ b, a };
            });
        return edges;
    }

    void runCase(const char* label, const Graph& graph, Vertex start, Vertex goal)
    {
        std::cout << label << '\n';

        const auto path = shortestPathBFS(graph, start, goal);
        const auto order = depthFirstOrder(graph, start);

        std::cout << "BFS shortest path: ";
        if (path.empty())
        {
            std::cout << "Empty path (goal unreachable)";
        }
        else
        {
            printBuildings(path, " -> ");
            const auto steps = path.size() - 1;
            std::cout << " (" << steps
                << (steps == 1 ? " walkway)" : " walkways)");
        }

        std::cout << "\nDFS visit order:   ";
        printBuildings(order, ", ");
        std::cout << "\n\n";
    }
}

int main()
{
    constexpr std::size_t buildingCount = 6;
    constexpr Vertex A = 0, B = 1, C = 2, D = 3, E = 4, F = 5;

    const std::vector<Edge> walkways = {
        {A, B}, {A, C}, {B, D}, {C, E}, {D, E}, {E, F}
    };

    const Graph campus = buildGraph(buildingCount, walkways);
    const Graph closedCE = buildGraph(buildingCount, closeWalkway(walkways, C, E));
    const Graph closedEF = buildGraph(buildingCount, closeWalkway(walkways, E, F));

    std::cout << "Campus Graph Search\n\n";

    runCase("Case 1: Original campus, A to F", campus, A, F);
    runCase("Case 2: Close C-E in both directions, A to F", closedCE, A, F);
    runCase("Case 3: Close E-F in the original campus, A to F", closedEF, A, F);
    runCase("Case 4: Original campus, A to A", campus, A, A);

    return 0;
}
