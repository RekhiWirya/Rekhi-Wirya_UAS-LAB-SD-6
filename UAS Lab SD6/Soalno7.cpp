#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

struct Edge {
    string to;
    int weight;
};

struct Node {
    string vertex;
    int distance;
    
    bool operator>(const Node& other) const {
        return distance > other.distance;
    }
};

class Graph {
private:
    map<string, vector<Edge>> adjList;
    
public:
    void addEdge(string from, string to, int weight) {
        adjList[from].push_back({to, weight});
        adjList[to].push_back({from, weight});
    }
    
    void printGraph() {
        cout << "\n=== REPRESENTASI GRAF (ADJACENCY LIST) ===" << endl;
        for (auto& pair : adjList) {
            cout << pair.first << " -> ";
            for (int i = 0; i < pair.second.size(); i++) {
                cout << pair.second[i].to << "(" << pair.second[i].weight << " km)";
                if (i < pair.second.size() - 1) cout << ", ";
            }
            cout << endl;
        }
    }
    
    void dijkstra(string start, string end) {
        map<string, int> dist;
        map<string, string> parent;
        map<string, bool> visited;
        
        for (auto& pair : adjList) {
            dist[pair.first] = INT_MAX;
            visited[pair.first] = false;
        }
        dist[start] = 0;
        
        priority_queue<Node, vector<Node>, greater<Node>> pq;
        pq.push({start, 0});
        
        while (!pq.empty()) {
            Node current = pq.top();
            pq.pop();
            
            string u = current.vertex;
            
            if (visited[u]) continue;
            visited[u] = true;
            
            for (Edge& edge : adjList[u]) {
                string v = edge.to;
                int weight = edge.weight;
                
                if (!visited[v] && dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({v, dist[v]});
                }
            }
        }
        
        cout << "\n=== JALUR TERPENDEK ===" << endl;
        cout << "Dari: " << start << endl;
        cout << "Ke: " << end << endl;
        
        if (dist[end] == INT_MAX) {
            cout << "Tidak ada jalur yang tersedia!" << endl;
            return;
        }
        
        vector<string> path;
        string current = end;
        
        while (current != start) {
            path.push_back(current);
            current = parent[current];
        }
        path.push_back(start);
        
        reverse(path.begin(), path.end());
        
        cout << "\nRute: ";
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
        cout << "Total Jarak: " << dist[end] << " km" << endl;
    }
};

int main() {
    Graph g;
    
    g.addEdge("Medan", "Tebing Tinggi", 70);
    g.addEdge("Medan", "Brastagi", 60);
    g.addEdge("Tebing Tinggi", "Pematangsiantar", 50);
    g.addEdge("Brastagi", "Sidikalang", 90);
    g.addEdge("Brastagi", "Pematangsiantar", 80);
    g.addEdge("Pematangsiantar", "Parapat", 45);
    g.addEdge("Pematangsiantar", "Sidikalang", 65);
    g.addEdge("Sidikalang", "Parapat", 120);
    
    g.printGraph();
    
    string start, end;
    cout << "\nMasukkan vertex asal: ";
    getline(cin, start);
    cout << "Masukkan vertex tujuan: ";
    getline(cin, end);
    
    g.dijkstra(start, end);
    
    return 0;
}
