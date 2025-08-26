#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>


#define DFS_FIRST       0
#define DFS_TRANSPOSE   1


// Projeto_2_ASA



class Graph {

    private:
        int vertices;
        std::vector<std::vector<int>> adjList;
    
    public:

        Graph(int V) : vertices(V), adjList(V) {}

        // Adds an edge to a graph
        void addEdge(int u, int v) {
            adjList[u].push_back(v);
        }

        // Function that performs a DFS to a part of the graph
        void dfs_visit(int s, std::vector<bool>& visited, 
                        std::stack<int>& dfsStack, std::stack<int>& finishingStack,
                        std::vector<int>& scc, int scc_ID, int mode) {
            
            dfsStack.push(s);
            while (!dfsStack.empty()) {

                int u = dfsStack.top();
                visited[u] = true;
                bool allNeighborsVisited = true;

                for (int v : adjList[u]) {
                    if (!visited[v]) {
                        dfsStack.push(v);
                        visited[v] = true;
                        allNeighborsVisited = false;
                        break;
                    }
                }

                if (allNeighborsVisited) {
                    if (mode == DFS_TRANSPOSE)
                        scc[u] = scc_ID;        // Gives to the vertex the corresponding SCC ID
                    dfsStack.pop();
                    if (mode == DFS_FIRST)
                        finishingStack.push(u); // Forms the stack that is going to be used in the second DFS
                }
            }
        }

        // Performs the first DFS to a graph
        void iterative_dfs(std::stack<int>& finishingStack, 
                        std::stack<int>& dfsStack, std::vector<int>& scc) {

            std::vector<bool> visited(vertices, false);

            for (int i = 0; i < vertices; ++i) {
                if (!visited[i]) {
                    dfs_visit(i, visited, dfsStack, 
                                finishingStack, scc, 0, DFS_FIRST);
                }
            }
        }

        // Performs the second DFS to the transposed graph and identifies the SCCs
        int iterative_dfs_tran(std::stack<int>& finishingStack, 
                            std::stack<int>& dfsStack, std::vector<int>& scc) {

            std::vector<bool> visited(vertices, false);

            int scc_ID = 1; // The identifier for each vertex to know its correspondent SCC
            while (!finishingStack.empty()) {
                int vertex = finishingStack.top();
                finishingStack.pop();

                if (!visited[vertex]) {
                    dfs_visit(vertex, visited, dfsStack, finishingStack,        
                                scc, scc_ID,  DFS_TRANSPOSE);
                    scc_ID++;
                }
            }
            return scc_ID--;
        }

        // Transposes a graph
        void transposeGraph() {

            std::vector<std::vector<int>> transposed(vertices);

            for (int u = 0; u < vertices; ++u) {
                for (int v : adjList[u]) {
                    transposed[v].push_back(u);
                }
            }
            adjList = transposed;
        }

        // Calculates and prints the maximum jump possible
        void longestPath(std::stack<int>& finishingStack_copy,
                        std::vector<int>& scc, int nr_SCC) {

            std::vector<int> dist(nr_SCC, 0);

            std::vector<int*> dist_ptr(vertices);
            for (int i = 0; i < vertices; i++) {
                dist_ptr[i] = &dist[scc[i] - 1];
            }

            while (!finishingStack_copy.empty()) {
                int u = finishingStack_copy.top();
                finishingStack_copy.pop();

                for (int v : adjList[u]) {

                    // If u and v don't belong to the same SCC, the value is updated
                    if (scc[u] != scc[v]) {
                        *dist_ptr[v] = std::max(*dist_ptr[v], *dist_ptr[u] + 1);
                    }
                }
            }

            int maxDist = *max_element(dist.begin(), dist.end());
            std::cout << maxDist << std::endl;
        }
};


int main() {

    // Improves the performance of input/output operations
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    // Retrives the number of vertexes and number of edges
    int num_people, num_rel;
    std::cin >> num_people >> num_rel;
    Graph graph(num_people);

    // Retrives the edges
    for (int i = 0; i < num_rel; i++) {
        int x, y;
        std::cin >> x >> y;
        graph.addEdge(x - 1, y - 1);
    }

    std::stack<int> dfsStack;           // Auxiliar stack for the DFS
    std::stack<int> finishingStack;     // To have the topological order
    std::vector<int> scc(num_people);   // Each position has the SCC of each vertex

    graph.iterative_dfs(finishingStack, dfsStack, scc); // First DFS
    Graph graph_tran = graph;
    graph_tran.transposeGraph();        // Transposed graph to apply second DFS

    std::stack<int> finishingStack_copy = finishingStack;
    int nr_SCC = graph_tran.iterative_dfs_tran(finishingStack, dfsStack, scc);  // Second DFS

    graph.longestPath(finishingStack_copy, scc, nr_SCC);  //Also uses the topological order

    return 0;
}
