class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<pair<int,int>>> adj(n);        // {neighbour, weight}
        for(auto &e : edges){
            adj[e[0]].push_back({e[1], e[2]});
            adj[e[1]].push_back({e[0], e[2]});
        }

        int cntCity = n;
        int cityNo = -1;

        for(int city = 0; city < n; city++){
            vector<int> dist(n, INT_MAX);
            priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq; // {distance, node}

            dist[city] = 0;
            pq.push({0, city});

            while(!pq.empty()){
                auto [d, node] = pq.top();
                pq.pop();

                if(d > dist[node]) continue;          // old entry, skip

                for(auto [next, wt] : adj[node]){
                    if(d + wt < dist[next]){
                        dist[next] = d + wt;
                        pq.push({dist[next], next});
                    }
                }
            }

            int cnt = 0;
            for(int i = 0; i < n; i++){
                if(dist[i] <= distanceThreshold) cnt++;
            }

            if(cnt <= cntCity){
                cntCity = cnt;
                cityNo = city;
            }
        }
        return cityNo;
    }
};