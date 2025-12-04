#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

struct Edge {
    int from, to, distance, cost;
};

void bellmanFord(int V, int E, int start, vector<Edge>& edges) {
    vector<long long> dist(V, LLONG_MAX);
    vector<long long> cost(V, LLONG_MAX);
    vector<int> parent(V, -1);
    
    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int u = edges[j].from;
            int v = edges[j].to;
            int d = edges[j].distance;
            int c = edges[j].cost;
            
            if (dist[u] != LLONG_MAX) {
                if (dist[u] + d < dist[v]) {
                    dist[v] = dist[u] + d;
                    cost[v] = cost[u] + c;
                    parent[v] = u;
                } 
                else if (dist[u] + d == dist[v] && cost[u] + c < cost[v]) {
                    cost[v] = cost[u] + c;
                    parent[v] = u;
                
            }
        
    }
    
    for (int j = 0; j < E; j++) {
        int u = edges[j].from;
        int v = edges[j].to;
        int d = edges[j].distance;
        
        if (dist[u] != LLONG_MAX && dist[u] + d < dist[v]) {
            cout << "Terdapat negative cycle!" << endl;
            return;
        }
    }

    cout << "\n=== JARAK TERPENDEK DARI KOS " << start << " ===" << endl;
    for (int i = 0; i < V; i++) {
        cout << "Ke Kos " << i << ": ";
        if (dist[i] == LLONG_MAX) {
            cout << "TIDAK TERJANGKAU" << endl;
        } else {
            cout << dist[i] << " meter" << endl;
        }
    }
    
    cout << "\n=== BIAYA TERMURAH DARI KOS " << start << " ===" << endl;
    for (int i = 0; i < V; i++) {
        cout << "Ke Kos " << i << ": ";
        if (cost[i] == LLONG_MAX) {
            cout << "TIDAK TERJANGKAU" << endl;
        } else {
            cout << "Rp " << cost[i] << endl;
        }
    }
    
    int lastKos = V - 1;
    cout << "\n=== JALUR KE KOS " << lastKos << " ===" << endl;
    
    if (dist[lastKos] == LLONG_MAX) {
        cout << "Tidak ada jalur ke kos " << lastKos << endl;
    } else {
        vector<int> path;
        int current = lastKos;
        
        cout << "Jalur: ";
        for (int i = 0; i < path.size(); i++) {
            cout << "Kos " << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
        cout << "Total jarak: " << dist[lastKos] << " meter" << endl;
        cout << "Total biaya: Rp " << cost[lastKos] << endl;
    }
}

int main() {
    int V, E, start;
    cout << "Masukkan jumlah kos, jumlah jalan, dan kos awal: ";
    cin >> V >> E >> start;
    
    vector<Edge> edges(E);
    cout << "Masukkan data jalan (kos_asal kos_tujuan jarak biaya):\n";
    for (int i = 0; i < E; i++) {
        cin >> edges[i].from >> edges[i].to >> edges[i].distance >> edges[i].cost;
    }
    
    bellmanFord(V, E, start, edges);
    
    return 0;
}
