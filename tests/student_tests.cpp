#include "GraphSearch.h"

#include <iostream>
#include <string>
#include <vector>

namespace
{
    int passed = 0;
    int failed = 0;

    // Print numeric IDs and adjacency lists, including empty vectors.
    void printValue(Vertex value)
    {
        std::cout << value;
    }

    template <typename T>
    void printValue(const std::vector<T>& values)
    {
        std::cout << '[';
        for (std::size_t i = 0; i < values.size(); ++i)
        {
            if (i != 0)
            {
                std::cout << ", ";
            }
            printValue(values[i]);
        }
        std::cout << ']';
    }

    // Compare actual results with independently specified expected results.
    // Unlike assert, these checks remain active in release builds.
    template <typename T>
    void check(const std::string& name, const T& expected, const T& actual)
    {
        const bool matches = (expected == actual);
        if (matches)
        {
            ++passed;
        }
        else
        {
            ++failed;
        }

        std::cout << (matches ? "[PASS] " : "[FAIL] ") << name << '\n';
        std::cout << "  Expected: ";
        printValue(expected);
        std::cout << "\n  Actual:   ";
        printValue(actual);
        std::cout << '\n';
    }

    // A route with n vertices uses n - 1 walkways.
    // An empty path means the goal is unreachable, not zero walkways.
    void printWalkwayCount(const std::vector<Vertex>& path)
    {
        if (path.empty())
        {
            std::cout << "N/A (goal unreachable)";
        }
        else
        {
            std::cout << path.size() - 1;
        }
    }

    void checkSearches(const std::string& name, const Graph& graph,
        Vertex start, Vertex goal,
        const std::vector<Vertex>& expectedPath,
        const std::vector<Vertex>& expectedOrder)
    {
        const std::vector<Vertex> actualPath = shortestPathBFS(graph, start, goal);
        check(name + " - BFS", expectedPath, actualPath);
        std::cout << "  Expected walkways: ";
        printWalkwayCount(expectedPath);
        std::cout << "\n  Actual walkways:   ";
        printWalkwayCount(actualPath);
        std::cout << '\n';

        check(name + " - DFS", expectedOrder,
            depthFirstOrder(graph, start));
    }
}

int main()
{
    std::cout << "Assignment 5 - Student Tests\n"
        << "Campus IDs: A=0, B=1, C=2, D=3, E=4, F=5\n\n";

    const std::vector<Edge> campusEdges = {
        {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}
    };
    const Graph campus = buildGraph(6, campusEdges);
    const Graph expectedCampus = {
        {1, 2}, {0, 3}, {0, 4}, {1, 4}, {2, 3, 5}, {4}
    };
    check("Original campus adjacency list", expectedCampus, campus);

    // All four required campus cases use hard-coded expected answers.
    checkSearches("Case 1: Original campus, A to F", campus, 0, 5,
        { 0, 2, 4, 5 }, { 0, 1, 3, 4, 2, 5 });

    const Graph closedCE = buildGraph(6, {
        {0, 1}, {0, 2}, {1, 3}, {3, 4}, {4, 5}
        });
    check("C-E closure adjacency list",
        Graph{ {1, 2}, {0, 3}, {0}, {1, 4}, {3, 5}, {4} }, closedCE);
    checkSearches("Case 2: Close C-E, A to F", closedCE, 0, 5,
        { 0, 1, 3, 4, 5 }, { 0, 1, 3, 4, 5, 2 });

    // Start again with the original walkways, removing only E-F.
    const Graph closedEF = buildGraph(6, {
        {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}
        });
    check("E-F closure adjacency list",
        Graph{ {1, 2}, {0, 3}, {0, 4}, {1, 4}, {2, 3}, {} }, closedEF);
    checkSearches("Case 3: Close E-F, A to F", closedEF, 0, 5,
        {}, { 0, 1, 3, 4, 2 });

    checkSearches("Case 4: Original campus, A to A", campus, 0, 0,
        { 0 }, { 0, 1, 3, 4, 2, 5 });

    // Changed input: a diamond graph with shuffled, repeated and reversed
    // edges, plus an isolated vertex 4. Two shortest routes lead to vertex 3.
    const Graph changed = buildGraph(5, {
        {2, 3}, {0, 2}, {3, 1}, {1, 0}, {0, 1}, {2, 3}, {3, 2}
        });
    const Graph expectedChanged = { {1, 2}, {0, 3}, {0, 3}, {1, 2}, {} };
    check("Changed input: sorted, unique, two-way neighbors",
        expectedChanged, changed);
    checkSearches("Changed input: equal shortest routes, 0 to 3", changed,
        0, 3, { 0, 1, 3 }, { 0, 1, 3, 2 });

    std::cout << "\nSummary: " << passed << " passed, " << failed
        << " failed, " << passed + failed << " total checks.\n";
    return failed == 0 ? 0 : 1;
}
