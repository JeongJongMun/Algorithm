#include <iostream>
#include <set>
#include <vector>
#include <string>
#include <stack>

int N, M;
int DX[4] = {0, 0, -1, 1};
int DY[4] = {-1, 1, 0, 0};
std::vector<int> SIZE_MAP;

void dfs(std::vector<std::vector<int>>& id_maps, int y, int x, int id)
{
    id_maps[y][x] = id;
    SIZE_MAP[id]++;
    for (int i = 0; i < 4; ++i)
    {
        int ny = y + DY[i];
        int nx = x + DX[i];
        if (ny >= 0 && ny < N && nx >= 0 && nx < M && id_maps[ny][nx] == -2)
        {
            dfs(id_maps, ny, nx, id);
        }
    }
}

int main()
{
    std::cin >> N >> M;
    std::vector<std::vector<int>> id_map(N, std::vector<int>(M, 0));
    
    for (int i = 0; i < N; ++i)
    {
        std::string s;
        std::cin >> s;
        for (int j = 0; j < s.length(); ++j)
        {
            // -1 = 벽
            // -2 = 아직 id가 부여되지 않음
            id_map[i][j] = s[j] == '1' ? -1 : -2;
        }
    }
    
    int id = 0;
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            if (id_map[i][j] == -2)
            {
                SIZE_MAP.push_back(0);
                dfs(id_map, i, j, id);
                id++;
            }
        }
    }
    
    std::set<int> id_set;
    for (int i = 0; i < N; ++i)
    {
        for (int j = 0; j < M; ++j)
        {
            if (id_map[i][j] == -1)
            {
                for (int k = 0; k < 4; ++k)
                {
                    int ni = i + DY[k];
                    int nj = j + DX[k];
                    if (ni >= 0 && ni < N && nj >= 0 && nj < M && id_map[ni][nj] != -1)
                    {
                        id_set.insert(id_map[ni][nj]);
                    }
                }
                
                int count = 1;
                for (const auto& unique_id : id_set)
                {
                    count += SIZE_MAP[unique_id];
                }
                id_set.clear();
                
                std::cout << count % 10;
            }
            else
            {
                std::cout << 0;
            }
        }
        std::cout << '\n';
    }
    
    return 0;
}