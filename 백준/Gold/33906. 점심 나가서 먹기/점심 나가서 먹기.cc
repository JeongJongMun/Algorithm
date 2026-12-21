#include <iostream>
#include <vector>
#include <queue>

struct edge
{
    int dest;
    int cost;
    
    edge(int d, int c) : dest(d), cost(c) {}
    
    bool operator<(const edge& other) const
    {
        return cost > other.cost;
    }
};

static int INF = 1e9;

void dijkstra(const std::vector<std::vector<edge>>& adj, std::vector<int>& dists, int start)
{
    std::priority_queue<edge> pq;
    pq.emplace(start, 0);
    dists[start] = 0;
    
    while (!pq.empty())
    {
        auto [node, cost] = pq.top();
        pq.pop();
        
        if (cost > dists[node]) continue;
        
        for (const auto& [dest, weight] : adj[node])
        {
            if (dists[dest] > cost + weight)
            {
                pq.emplace(dest, cost + weight);
                dists[dest] = cost + weight;
            }
        }
    }
}

int find_cheapest(const std::vector<int>& price, const std::vector<int>& dists)
{
    int cheapest = -1;
    for (int i = 1; i < price.size(); ++i)
    {
        if (price[i] == 0 || dists[i] == INF)
        {
            continue;
        }
        if (cheapest == -1 || price[i] < price[cheapest])
        {
            cheapest = i;
        }
    }
    
    return cheapest;
}

int main()
{
    int N, M;
    std::cin >> N >> M;
    
    std::vector<int> store(N + 1);
    std::vector<int> cafe(N + 1);
    
    for (int i = 1; i < N + 1; ++i)
    {
        std::cin >> store[i];
    }
    
    for (int i = 1; i < N + 1; ++i)
    {
        std::cin >> cafe[i];
    }
    
    std::vector<std::vector<edge>> adj(N + 1);
    for (int i = 0; i < M; ++i)
    {
        int u, v, w;
        std::cin >> u >> v >> w;
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);
    }
    
    std::vector<int> dists_from_home(N + 1, INF);
    std::vector<int> dists_from_cheapest(N + 1, INF);
    
    dijkstra(adj, dists_from_home, 1);
    
    int cheapest_store = find_cheapest(store, dists_from_home);
    int cheapest_cafe = find_cheapest(cafe, dists_from_home);
    
    dijkstra(adj, dists_from_cheapest, cheapest_store);
    
    std::cout << dists_from_home[cheapest_store] + dists_from_cheapest[cheapest_cafe] + dists_from_home[cheapest_cafe];
    
    return 0;
}