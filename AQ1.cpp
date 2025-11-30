#include <bits/stdc++.h>
using namespace std;

class Graph {
public:
    int V;
    vector<vector<pair<int,int>>> adj;
    Graph(int V) { 
        this->V = V; 
        adj.resize(V); 
    }

    void addEdge(int u, int v, int w=1) {
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }

//--------------------------------------------------

    void BFS(int start) {
        vector<int> vis(V,0);
        queue<int> q;
        q.push(start);
        vis[start] = 1;
        while(!q.empty()) {
            int u = q.front(); q.pop();
            cout << u << " ";
            for(auto &p : adj[u]) {
                int v = p.first;
                if(!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
        cout << endl;
    }
    
    //---------------------------------------------------------------

    void DFSUtil(int u, vector<int> &vis) {
        vis[u] = 1;
        cout << u << " ";
        for(auto &p : adj[u]) {
            int v = p.first;
            if(!vis[v]) DFSUtil(v, vis);
        }
    }

    void DFS(int start) {
        vector<int> vis(V,0);
        DFSUtil(start, vis);
        cout << endl;
    }
    
    //------------------------------------------------------

    int findSet(int v, vector<int> &parent) {
        if(v == parent[v]) return v;
        return parent[v] = findSet(parent[v], parent);
    }

    void unionSet(int a, int b, vector<int> &parent, vector<int> &rank) {
        a = findSet(a, parent);
        b = findSet(b, parent);
        if(a != b) {
            if(rank[a] < rank[b]) swap(a,b);
            parent[b] = a;
            if(rank[a] == rank[b]) rank[a]++;
        }
    }
    
    //-----------------------------------------------------------

    void Kruskal() {
        vector<tuple<int,int,int>> edges;
        for(int u=0;u<V;u++) 
            for(auto &p : adj[u])
                if(u < p.first)
                    edges.emplace_back(p.second, u, p.first);
        
        sort(edges.begin(), edges.end());

        vector<int> parent(V), rank(V,0);
        for(int i=0;i<V;i++) parent[i]=i;

        int total = 0;
        for(auto &e : edges) {
            int w,u,v;
            tie(w,u,v) = e;
            if(findSet(u,parent) != findSet(v,parent)) {
                total += w;
                unionSet(u,v,parent,rank);
                cout << u << " - " << v << " : " << w << endl;
            }
        }
        cout << "Total Weight: " << total << endl;
    }

    void Prim(int start) {
        vector<int> key(V, INT_MAX), vis(V,0), parent(V,-1);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

        key[start] = 0;
        pq.push({0,start});

        while(!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            if(vis[u]) continue;
            vis[u] = 1;

            for(auto &p : adj[u]) {
                int v = p.first, w = p.second;
                if(!vis[v] && w < key[v]) {
                    key[v] = w;
                    parent[v] = u;
                    pq.push({key[v], v});
                }
            }
        }

        int total = 0;
        for(int v=0; v<V; v++) {
            if(parent[v] != -1) {
                cout << parent[v] << " - " << v << " : " << key[v] << endl;
                total += key[v];
            }
        }
        cout << "Total Weight: " << total << endl;
    }
    
    //--------------------------------------------------------------------------------------------

    void Dijkstra(int start) {
	    vector<int> dist(V, INT_MAX);
	    dist[start] = 0;
	
	    priority_queue<
	        pair<int,int>,
	        vector<pair<int,int>>,
	        greater<pair<int,int>>
	    > pq;
	
	    pq.push(make_pair(0, start));
	
	    while (!pq.empty()) {
	        pair<int,int> top = pq.top();
	        pq.pop();
	
	        int d = top.first;
	        int u = top.second;
	
	        if (d != dist[u]) continue;
	
	        for (auto &p : adj[u]) {
	            int v = p.first;
	            int w = p.second;
	
	            if (dist[u] + w < dist[v]) {
	                dist[v] = dist[u] + w;
	                pq.push(make_pair(dist[v], v));
	            }
	        }
	    }
	
	    for (int i = 0; i < V; i++) {
	        cout << "Distance to " << i << " = " << dist[i] << endl;
	    }
	}

};

int main() {
    Graph g(6);
    g.addEdge(0,1,4);
    g.addEdge(0,2,2);
    g.addEdge(1,2,1);
    g.addEdge(1,3,5);
    g.addEdge(2,3,8);
    g.addEdge(3,4,6);
    g.addEdge(4,5,3);

    cout << "BFS: "; 
    g.BFS(0);

    cout << "DFS: "; 
    g.DFS(0);

    cout << "\nKruskal MST:\n";
    g.Kruskal();

    cout << "\nPrim MST:\n";
    g.Prim(0);

    cout << "\nDijkstra:\n";
    g.Dijkstra(0);

    return 0;
}

