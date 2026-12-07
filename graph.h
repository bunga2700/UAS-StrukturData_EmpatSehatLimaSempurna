#ifndef GRAPH_H
#define GRAPH_H

#include "data_structures.h"

class Graph {
private:
    int numVertices;
    vector<vector<Edge>> adjList;

public:
    Graph(int vertices) : numVertices(vertices) {
        adjList.resize(vertices);
    }

    void addEdge(int from, int to, int weight) {
        adjList[from].push_back({to, weight});
        adjList[to].push_back({from, weight});
    }

    void buildFromEdges(vector<tuple<int,int,int>>& edges) {
        for (int i = 0; i < edges.size(); i++) {
            int u = get<0>(edges[i]);
            int v = get<1>(edges[i]);
            int w = get<2>(edges[i]);
            addEdge(u, v, w);
        }
    }

    int getNumVertices() { return numVertices; }
    vector<vector<Edge>>& getAdjList() { return adjList; }

    void displayGraph() {
        cout << "\n=== ADJACENCY LIST GRAPH ===" << endl;
        for (int i = 0; i < numVertices; i++) {
            cout << "Titik " << i << " -> ";
            for (int j = 0; j < adjList[i].size(); j++) {
                cout << adjList[i][j].to << "(w=" << adjList[i][j].weight << ") ";
            }
            cout << endl;
        }
    }
};

void bfsTraversal(Graph& graph, int start) {
    vector<bool> visited(graph.getNumVertices(), false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "\n=== BFS TRAVERSAL (Mulai dari Titik " << start << ") ===" << endl;
    cout << "Urutan kunjungan: ";

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        cout << current << " ";

        vector<Edge> neighbors = graph.getAdjList()[current];
        sort(neighbors.begin(), neighbors.end(),
             [](const Edge& a, const Edge& b) { return a.weight < b.weight; });

        for (int i = 0; i < neighbors.size(); i++) {
            if (!visited[neighbors[i].to]) {
                visited[neighbors[i].to] = true;
                q.push(neighbors[i].to);
            }
        }
    }
    cout << endl;
}

void dfsTraversal(Graph& graph, int start) {
    vector<bool> visited(graph.getNumVertices(), false);
    stack<int> s;

    s.push(start);

    cout << "\n=== DFS TRAVERSAL (Mulai dari Titik " << start << ") ===" << endl;
    cout << "Urutan kunjungan: ";

    while (!s.empty()) {
        int current = s.top();
        s.pop();

        if (!visited[current]) {
            visited[current] = true;
            cout << current << " ";

            vector<Edge> neighbors = graph.getAdjList()[current];
            sort(neighbors.begin(), neighbors.end(),
                 [](const Edge& a, const Edge& b) { return a.weight > b.weight; });

            for (int i = 0; i < neighbors.size(); i++) {
                if (!visited[neighbors[i].to]) {
                    s.push(neighbors[i].to);
                }
            }
        }
    }
    cout << endl;
}

void dfsRecursiveHelper(Graph& graph, int current, vector<bool>& visited) {
    visited[current] = true;
    cout << current << " ";

    vector<Edge> neighbors = graph.getAdjList()[current];
    sort(neighbors.begin(), neighbors.end(),
         [](const Edge& a, const Edge& b) { return a.weight < b.weight; });

    for (int i = 0; i < neighbors.size(); i++) {
        if (!visited[neighbors[i].to]) {
            dfsRecursiveHelper(graph, neighbors[i].to, visited);
        }
    }
}

void dfsRecursive(Graph& graph, int start) {
    vector<bool> visited(graph.getNumVertices(), false);
    cout << "\n=== DFS RECURSIVE (Mulai dari Titik " << start << ") ===" << endl;
    cout << "Urutan kunjungan: ";
    dfsRecursiveHelper(graph, start, visited);
    cout << endl;
}

void menuGraphTraversal(Graph& graph) {
    clearScreen();
    cout << "=== FITUR 5: SIMULASI REKOMENDASI URUTAN KUNJUNGAN ===" << endl;
    cout << "1. BFS Traversal (dari Terminal/Titik 0)" << endl;
    cout << "2. DFS Traversal Iteratif (dari Terminal/Titik 0)" << endl;
    cout << "3. DFS Traversal Rekursif (dari Terminal/Titik 0)" << endl;
    cout << "4. Tampilkan Graph" << endl;
    cout << "5. Kembali" << endl;
    cout << "Pilihan: ";

    int choice;
    cin >> choice;

    switch (choice) {
        case 1:
            bfsTraversal(graph, 0);
            break;
        case 2:
            dfsTraversal(graph, 0);
            break;
        case 3:
            dfsRecursive(graph, 0);
            break;
        case 4:
            graph.displayGraph();
            break;
        case 5:
            return;
        default:
            cout << "Pilihan tidak valid!" << endl;
    }
    pressEnter();
}

#endif