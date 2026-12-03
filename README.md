# CIS 277 Assignment 5: Campus Graph Search

## Student

- Name: Alexander Reynolds
- Course: CIS-277-B010.2026FA

## Design

The campus will be represented by an adjacency list made from a vector of vectors. Each building will have an ID from 0 to 5. All walkways are two-way, so I will add the first building to the second building's neighbor list, and the second to the first building's neighbor list.
For BFS, I will use a queue with the IDs of buildings that have been discovered, but not processed. When an unvisited neighbor is discovered, I will mark it as visited, record its parent, and add it to the queue. Once the destination is reached, I will follow the parents backwards to determine the route.
For DFS, I will use a recursive function that marks each building as visited, and adds it to the traversal order. When a building has no unvisited neighbors, the function returns to the previous call, checking its remaining neighbors.
The BFS implementation follows the same approach as the in-class exercise, including using a queue, a visited vector, parent tracking, and reversing the reconstructed route, however none of the code was directly reused from the in-class assignment. The implementation was changed to support any number of vertices and walkway pairs, instead of a fixed campus.

Campus Graph:
```text
      A(0)
     /    \
   B(1)   C(2)
     |      |
   D(3)---E(4)---F(5)
```

Predicted BFS path from A to F: A -> C -> E -> F
Predicted DFS visit order from A: A -> B -> D -> E -> C -> F

Predicted BFS Queue after Processing A: [B, C]
Predicted BFS Queue after Processing B: [C, D]
Predicted BFS Queue after Processing C: [D, E]

Predicted First DFS call that finishes: DFS(C)
Predicted DFS call that resumes: DFS(E)

Changes from initial plan:

The final implementation follows my initial plan with a few additions. The adjacency list supports any number of vertices instead of only six buildings. Neighbor lists are sorted in ascending order, and duplicate neighbors are removed.
For BFS, the route is reversed after following the parents backwards so that it is returned in the correct travel order. BFS also returns an empty vector if the destination is unreachable and a single vertex if the start and destination are the same.
For DFS, a separate recursive helper function is used, and a new visited vector is created for each search.

## How to Compile

```sh
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests
```

## How to Run

```sh
./campus_search
./student_tests
```

On Windows PowerShell, use `.\campus_search.exe` and `.\student_tests.exe` after building.

## Tests and Results

| Input / case | Expected BFS | Expected DFS | Actual BFS | Actual DFS | Pass/fail |
| --- | --- | --- | --- | --- |
| Original campus, A to F | A-C-E-F (3 walkways) | A, B, D, E, C, F | A -> C -> E -> F (3 walkways) | A, B, D, E, C, F | PASS |
| Remove C-E, A to F | A-B-D-E-F (4 walkways) | A, B, D, E, F, C | A -> B -> D -> E -> F (4 walkways) | A, B, D, E, F, C | PASS |
| Remove E-F from original, A to F | Empty | A, B, D, E, C | Empty path (goal unreachable) | A, B, D, E, C | PASS |
| Original campus, A to A | A (0 walkways) | A, B, D, E, C, F | A (0 walkways) | A, B, D, E, C, F | PASS |
| Changed-input diamond graph, 0 to 3 | 0-1-3 (2 walkways) | 0, 1, 3, 2 | [0, 1, 3] 2 walkways | [0, 1, 3, 2] | PASS |

The changed-input graph contains five vertices (0 through 4) and the following edge pairs: (2,3), (0,2), (3,1), (1,0), (0,1), (2,3), and (3,2).
This test verifies that duplicate and reversed edges are removed, neighbors are sorted in ascending order, and BFS and DFS work correctly on a different graph.

All 14 independent checks passed, including four graph construction checks, five BFS checks, and five DFS checks.

validate.py: 11/11 checks passed.
public_tests.cpp: 11/11 checks passed.

## Analysis Questions

1. BFS uses a FIFO queue. Since C was added to the queue while processing A, it remains ahead of D, which is added while processing B. As C is processed before D, C discovers E first and is recorded as its parent. When D is processed, E is already marked as visited, so its parent cannot change.
2. When the DFS call for C finds both of its neighbors, A and E, have already been visited, it exits and returns to the previous DFS call, DFS(E). 
3. V is the number of vertices, and E is the number of edges. For BFS, the time complexity is O(V + E), because each vertex is visited at most once, and each adjacency list is examined at most once. DFS also has a time complexity of O(V + E), as each vertex is visited at most once, and then its neighbors are examined. BFS has an auxiliary space of O(V), as the visited vector, parent vector, queue, and returned path each require at most O(V) space. The DFS also has an auxiliary space complexity of O(V), as the visited vector, recursive call stack, and returned traversal order each require at most O(V) space. These space complexities exclude the original adjacency list but include the returned vectors.


## AI Use
I used ChatGPT to create the files used in this project. I checked the code generated by ChatGPT by compiling it locally and running it, with all 14 checks passing. When creating the student_tests file, ChatGPT automatically created many additional changed-input tests instead of the one required, so I reduced it down to the 4 required campus tests, and one changed-input test. A design choice was sorting the adjacency lists in ascending order, and removing duplicate neighbors. The changed-input diamond graph tests this by including unsorted, duplicate, and reversed edge pairs. While working on this assignment I learned how the order of neighbors in an adjacency list affects the results of BFS and DFS. I also learned why marking vertices as visited when they are added to the queue is important for preventing duplicate visits and preserving the shortest path. 
