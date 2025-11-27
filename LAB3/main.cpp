#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

const int INF = 1e9;

struct TestResult {
    int n;
    double density;
    double timeDijkstra;
    double timeFloyd;
};

// generate graph
vector<vector<int>> generateGraphMatrix(int n, double probability) {
    vector<vector<int>> matrix(n, vector<int>(n, INF));

    random_device rd;
    mt19937 gen(rd());
    bernoulli_distribution d(probability);
    uniform_int_distribution<> weightDist(1, 100); 

    for (int i = 0; i < n; ++i) {
        matrix[i][i] = 0;
        for (int j = 0; j < n; ++j) {
            if (i != j && d(gen)) {
                matrix[i][j] = weightDist(gen);
            }
        }
    }
    return matrix;
}

// convert
vector<vector<pair<int, int>>> matrixToAdjList(const vector<vector<int>>& matrix) {
    int n = matrix.size();
    vector<vector<pair<int, int>>> adj(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j && matrix[i][j] != INF) {
                adj[i].push_back({ j, matrix[i][j] });
            }
        }
    }
    return adj;
}


// floyd-warshall 
void floydWarshall(vector<vector<int>> dist) { 
    int n = dist.size();
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
}

// plus dejkstra 
void dijkstraSingle(int start, int n, const vector<vector<pair<int, int>>>& adj, vector<int>& dist) {
    dist.assign(n, INF);
    dist[start] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({ 0, start });

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({ dist[v], v });
            }
        }
    }
}

// dejkstra 
void repeatedDijkstra(int n, const vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(n);
    for (int i = 0; i < n; ++i) {
        dijkstraSingle(i, n, adj, dist);
    }
}


int main() {
    vector<int> sizes = { 10, 50, 100, 200 };
    vector<double> densities = { 0.1, 0.5, 0.9 }; 
    int iterations = 100; 

    cout << "N,Density,Time_Dijkstra_ms,Time_Floyd_ms" << endl;

    for (int n : sizes) {
        for (double p : densities) {
            double totalDijkstra = 0;
            double totalFloyd = 0;


            for (int k = 0; k < iterations; ++k) {

                auto matrix = generateGraphMatrix(n, p);
                auto adjList = matrixToAdjList(matrix);


                auto startD = chrono::high_resolution_clock::now();
                repeatedDijkstra(n, adjList);
                auto endD = chrono::high_resolution_clock::now();
                totalDijkstra += chrono::duration<double, milli>(endD - startD).count();


                auto startF = chrono::high_resolution_clock::now();
                floydWarshall(matrix); 
                auto endF = chrono::high_resolution_clock::now();
                totalFloyd += chrono::duration<double, milli>(endF - startF).count();
            }

            cout << n << "," << p << ","
                << (totalDijkstra / iterations) << ","
                << (totalFloyd / iterations) << endl;
        }
    }

    return 0;
}