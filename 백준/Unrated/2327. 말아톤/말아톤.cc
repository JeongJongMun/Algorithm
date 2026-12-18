#include <iostream>
#include <vector>

int main()
{
	int H, N;
	std::cin >> H >> N;

	std::vector<int> dp(H + 1, -1);
	dp[0] = 1e9;
	
	for (int i = 0; i < N; ++i)
	{
		int h, s;
		std::cin >> h >> s;
		for (int sum = H; sum >= h; --sum)
		{
			if (dp[sum - h] < 0) continue;
			dp[sum] = std::max(dp[sum], std::min(dp[sum - h], s));
		}
	}
	
	std::cout << dp[H];
	
	return 0;
}