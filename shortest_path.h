#ifndef SHORTEST_PATH_H
#define SHORTEST_PATH_H

#include "data_structures.h"
#include "graph.h"

const int BIAYA_PER_KM = 3500;

struct ShortestPathResult {
    vector<int> distance;
    vector<int> parent;
};

struct MSTResult {
    vector<pair<pair<int,int>, int>> edges;
    int totalWeight;
};

typedef priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> MinHeap;

ShortestPathResult dijkstra(Graph& graph, int source) {
    int n = graph.getNumVertices();
    ShortestPathResult result;
    result.distance.assign(n, INT_MAX);
    result.parent.assign(n, -1);
    result.distance[source] = 0;

    MinHeap pq;
    pq.push({0, source});

    while (!pq.empty()) {
        int dist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (dist > result.distance[u]) continue;

        vector<Edge>& neighbors = graph.getAdjList()[u];
        for (int i = 0; i < neighbors.size(); i++) {
            int v = neighbors[i].to;
            int newDist = result.distance[u] + neighbors[i].weight;

            if (newDist < result.distance[v]) {
                result.distance[v] = newDist;
                result.parent[v] = u;
                pq.push({newDist, v});
            }
        }
    }
    return result;
}

void tampilkanRuteTerpendek(ShortestPathResult& result, int source, int destination) {
    if (result.distance[destination] == INT_MAX) {
        cout << "Tidak ada rute dari " << source << " ke " << destination << endl;
        return;
    }

    vector<int> path;
    for (int cur = destination; cur != -1; cur = result.parent[cur]) {
        path.push_back(cur);
    }
    reverse(path.begin(), path.end());

    cout << "\n=== RUTE TERPENDEK ===" << endl;
    cout << "Dari Titik " << source << " ke Titik " << destination << endl;
    cout << "Rute      : ";
    for (int i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i < path.size() - 1) cout << " -> ";
    }
    cout << endl;
    cout << "Jarak     : " << result.distance[destination] << " km" << endl;
    cout << "Biaya     : " << formatRupiah(result.distance[destination] * BIAYA_PER_KM) << endl;
}

void tampilkanSemuaRute(ShortestPathResult& result, int source) {
    cout << "\n=== RUTE TERPENDEK DARI TITIK " << source << " ===" << endl;
    cout << left << setw(12) << "Tujuan" << setw(14) << "Jarak (km)"
         << right << setw(16) << "Biaya" << endl;
    garis('-', 42);
    for (int i = 0; i < result.distance.size(); i++) {
        if (i != source && result.distance[i] != INT_MAX) {
            cout << left << setw(12) << ("Titik " + to_string(i))
                 << setw(14) << result.distance[i]
                 << right << setw(16) << formatRupiah(result.distance[i] * BIAYA_PER_KM) << endl;
        }
    }
    garis('-', 42);
}

MSTResult primMST(Graph& graph, int start) {
    int n = graph.getNumVertices();
    MSTResult result;
    result.totalWeight = 0;

    vector<bool> inMST(n, false);
    vector<int> key(n, INT_MAX);
    vector<int> parent(n, -1);
    key[start] = 0;

    MinHeap pq;
    pq.push({0, start});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;

        if (parent[u] != -1) {
            result.edges.push_back({{parent[u], u}, key[u]});
            result.totalWeight += key[u];
        }

        vector<Edge>& neighbors = graph.getAdjList()[u];
        for (int i = 0; i < neighbors.size(); i++) {
            int v = neighbors[i].to;
            int weight = neighbors[i].weight;

            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                parent[v] = u;
                pq.push({weight, v});
            }
        }
    }
    return result;
}

void tampilkanMST(MSTResult& result) {
    cout << "\n=== MINIMUM SPANNING TREE (PRIM) ===" << endl;
    cout << "Jalur Shuttle Bus Minimum:" << endl;
    cout << left << setw(12) << "Dari" << setw(12) << "Ke" << setw(12) << "Jarak (km)" << endl;
    garis('-', 36);

    for (int i = 0; i < result.edges.size(); i++) {
        cout << left << setw(12) << ("Titik " + to_string(result.edges[i].first.first))
             << setw(12) << ("Titik " + to_string(result.edges[i].first.second))
             << setw(12) << result.edges[i].second << endl;
    }
    garis('=', 36);
    cout << "TOTAL JARAK    : " << result.totalWeight << " km" << endl;
    cout << "ESTIMASI BIAYA : " << formatRupiah(result.totalWeight * BIAYA_PER_KM) << endl;
}

void menuShortestPath(Graph& graph) {
    clearScreen();
    cout << "=== FITUR 6 & 7: RUTE TERPENDEK & MST ===" << endl;
    cout << "1. Hitung Rute Terpendek (Dijkstra) - Semua Tujuan" << endl;
    cout << "2. Hitung Rute Terpendek ke Titik Tertentu" << endl;
    cout << "3. Minimum Spanning Tree (Prim) - Jalur Shuttle Bus" << endl;
    cout << "4. Kembali" << endl;
    cout << "Pilihan: ";

    int choice = readInt();

    switch (choice) {
        case 1: {
            ShortestPathResult result = dijkstra(graph, 0);
            tampilkanSemuaRute(result, 0);
            break;
        }
        case 2: {
            cout << "Masukkan titik tujuan (0-9): ";
            int dest = readInt();
            if (dest < 0 || dest >= graph.getNumVertices()) {
                cout << "Titik tidak valid! Pilih 0-9." << endl;
                break;
            }
            ShortestPathResult result = dijkstra(graph, 0);
            tampilkanRuteTerpendek(result, 0, dest);
            break;
        }
        case 3: {
            MSTResult result = primMST(graph, 0);
            tampilkanMST(result);
            break;
        }
        case 4:
            return;
        default:
            cout << "Pilihan tidak valid!" << endl;
    }
    pressEnter();
}

#endif