#include <iostream>
#include <vector>
#include <queue>

struct info
{
    int index;
    int cost;
    
    info(int i, int c) : index(i), cost(c) {}
    
    bool operator<(const info& other) const
    {
        return cost > other.cost;
    }
};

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

int find_available_cheapest(std::priority_queue<info>& pq, const std::vector<int>& dists)
{
    int cheapest;
    do
    {
        cheapest = pq.top().index;
        pq.pop();
    }
    while (dists[cheapest] == INF);
    
    return cheapest;
}

int main()
{
    int N, M;
    std::cin >> N >> M;
    
    std::priority_queue<info> store;
    std::priority_queue<info> cafe;
    
    for (int i = 0; i < N; ++i)
    {
        int c;
        std::cin >> c;
        if (c == 0) c = INF + 1;
        store.emplace(i + 1, c);
    }
    
    for (int i = 0; i < N; ++i)
    {
        int c;
        std::cin >> c;
        if (c == 0) c = INF + 1;
        cafe.emplace(i + 1, c);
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
    
    int cheapest_store = find_available_cheapest(store, dists_from_home);
    int cheapest_cafe = find_available_cheapest(cafe, dists_from_home);
    
    dijkstra(adj, dists_from_cheapest, cheapest_store);
    
    std::cout << dists_from_home[cheapest_store] + dists_from_cheapest[cheapest_cafe] + dists_from_home[cheapest_cafe];
    
    return 0;
}