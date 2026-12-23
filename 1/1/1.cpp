#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <ctime>

using namespace std;

class PrimGraph {
private:
    int V;
    vector<vector<int>> adj; // Матрица смежности

public:
    PrimGraph(int vertices) : V(vertices), adj(vertices, vector<int>(vertices, 0)) {}

    void addEdge(int u, int v, int weight) {
        if (u < 0 || u >= V || v < 0 || v >= V || u == v || weight <= 0) return;
        if (adj[u][v] == 0 || weight < adj[u][v]) {
            adj[u][v] = weight;
            adj[v][u] = weight;
        }
    }

    int primMST(int start = 0) const {
        if (V <= 0 || start < 0 || start >= V) return -1;

        vector<int> minEdge(V, INT_MAX); 
        vector<int> parent(V, -1);       
        vector<bool> inMST(V, false);    

        minEdge[start] = 0;
        int totalWeight = 0;
        int addedEdges = 0;

        cout << "Рёбра   в порядке добавления (Прим):\n";

        for (int step = 0; step < V; ++step) {
            // Выбираем вершину вне MST с минимальным весом ребра подключения
            int u = -1;
            for (int j = 0; j < V; ++j) {
                if (!inMST[j] && (u == -1 || minEdge[j] < minEdge[u])) {
                    u = j;
                }
            }

            // Проверка графа на связность
            if (u == -1 || minEdge[u] == INT_MAX) {
                cout << "Граф не связный!\n";
                return -1;
            }

            inMST[u] = true;
            totalWeight += minEdge[u];

            // Вывод добавленных ребер по порядку
            if (parent[u] != -1) {
                cout << "  " << parent[u] << " - " << u << " (вес: " << minEdge[u] << ")\n";
                ++addedEdges;
            }

            // Обновляем минимальные веса рёбер до соседей вне MST
            for (int v = 0; v < V; ++v) {
                if (adj[u][v] > 0 && !inMST[v] && adj[u][v] < minEdge[v]) {
                    minEdge[v] = adj[u][v];
                    parent[v] = u;
                }
            }
        }

        if (addedEdges != V - 1 && V > 1) {
            cout << "Граф не связный!\n";
            return -1;
        }

        return totalWeight;
    }
};

struct Edge {
    int u, v, weight;
    Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
};

class KruskalGraph {
private:
    int V;
    vector<Edge> edges;

    // Поиск корня без сжатия пути и рангов
    int findSet(vector<int>& parent, int x) const {
        while (parent[x] != x) {
            x = parent[x];
        }
        return x;
    }

public:
    KruskalGraph(int vertices) : V(vertices) {}

    void addEdge(int u, int v, int weight) {
        if (u < 0 || u >= V || v < 0 || v >= V || u == v || weight <= 0) return;
        edges.emplace_back(u, v, weight);
    }
    //Поиск минимального остовного дерева
    int kruskalMST() {
        if (V <= 0) return -1;
        if (V == 1) return 0;

        // Сортируем все рёбра по возрастанию веса
        vector<Edge> sortedEdges = edges;
        sort(sortedEdges.begin(), sortedEdges.end(), [](const Edge& a, const Edge& b) {
            return a.weight < b.weight;
            });

        vector<int> parent(V);
        for (int i = 0; i < V; ++i) parent[i] = i;

        int totalWeight = 0;
        int edgesUsed = 0;
        //Построение дерева
        for (const Edge& e : sortedEdges) {
            int rootU = findSet(parent, e.u);
            int rootV = findSet(parent, e.v);

            if (rootU != rootV) {
                parent[rootU] = rootV;
                totalWeight += e.weight;
                ++edgesUsed;
                if (edgesUsed == V - 1) break;
            }
        }
        //Проверка связности графа
        if (edgesUsed != V - 1) {
            cout << "Граф не связный!\n";
            return -1;
        }

        return totalWeight;
    }
};

int main() {
    setlocale(LC_ALL, "ru");
    srand(static_cast<unsigned>(time(nullptr)));
    PrimGraph pg(6);
    pg.addEdge(0, 1, 4);
    pg.addEdge(0, 2, 3);
    pg.addEdge(1, 2, 2);
    pg.addEdge(1, 3, 2);
    pg.addEdge(2, 4, 3);
    pg.addEdge(3, 4, 5);
    pg.addEdge(4, 5, 5);

    int primWeight = pg.primMST(0);
    if (primWeight != -1) {
        cout << "Суммарный вес MST (Прим): " << primWeight << "\n\n";
    }
    const int N = 1000;
    KruskalGraph kg(N);
    for (int i = 1; i < N; ++i) {
        int parent = rand() % i;
        kg.addEdge(parent, i, rand() % 100 + 1);
    }
    for (int i = 0; i < 3000; ++i) {
        int u = rand() % N;
        int v = rand() % N;
        kg.addEdge(u, v, rand() % 100 + 1);
    }

    int kruskalWeight = kg.kruskalMST();
    if (kruskalWeight != -1) {
        cout << "Граф V = " << N << ": суммарный вес MST (Краскал) = " 
            << kruskalWeight << "\n";
    }

    return 0;
}