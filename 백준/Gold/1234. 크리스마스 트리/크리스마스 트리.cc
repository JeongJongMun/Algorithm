#include <iostream>

long long DP[11][101][101][101] = {};

int f(int n)
{
    int res = 1;
    for (int i = 2; i <= n; ++i)
    {
        res *= i;
    }
    return res;
}

int main()
{
    int N, R, G, B;
    std::cin >> N >> R >> G >> B;
    
    DP[0][0][0][0] = 1;
    
    for (int l = 1; l <= N; ++l)
    {
        for (int r = 0; r <= R; ++r)
        {
            for (int g = 0; g <= G; ++g)
            {
                for (int b = 0; b <= B; ++b)
                {
                    long long cur = DP[l - 1][r][g][b];
                    if (cur == 0) continue;
                    
                    // 1색
                    if (r + l <= R) DP[l][r + l][g][b] += cur;
                    if (g + l <= G) DP[l][r][g + l][b] += cur;
                    if (b + l <= B) DP[l][r][g][b + l] += cur;
                    
                    // 2색
                    if (l % 2 == 0)
                    {
                        long long two_color = cur * (f(l) / (f(l / 2) * f(l / 2)));
                        int nr = r + l / 2;
                        int ng = g + l / 2;
                        int nb = b + l / 2;
                        
                        // RG
                        if (nr <= R && ng <= G) DP[l][nr][ng][b] += two_color;
                        // RB
                        if (nr <= R && nb <= B) DP[l][nr][g][nb] += two_color;
                        // GB
                        if (ng <= G && nb <= B) DP[l][r][ng][nb] += two_color;
                    }
                    
                    // 3색 RGB
                    if (l % 3 == 0)
                    {
                        int nr = r + l / 3;
                        int ng = g + l / 3;
                        int nb = b + l / 3;
                        
                        if (nr <= R && ng <= G && nb <= B) DP[l][nr][ng][nb] += cur * (f(l) / (f(l / 3) * f(l / 3) * f(l / 3)));
                    }
                }
            }
        }
    }
    
    long long ans = 0;
    for (int r = 0; r <= R; ++r)
    {
        for (int g = 0; g <= G; ++g)
        {
            for (int b = 0; b <= B; ++b)
            {
                ans += DP[N][r][g][b];
            }
        }
    }

    std::cout << ans;

    return 0;
}