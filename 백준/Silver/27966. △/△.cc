#include <iostream>

int64_t combination(int n, int r)
{
	int64_t ans = 1;
	
	for (int i = n; i > n - r; --i)
	{
		ans *= i;
	}
	
	ans /= 2;
	
	return ans;
}

int main()
{
	int N;
	std::cin >> N;
	
	int64_t answer = 0;
	answer += N - 1;
	answer += combination(N - 1, 2) * 2;
	
	std::cout << answer << '\n';
	
	for (int i = 2; i < N + 1; ++i)
	{
		std::cout << 1 << ' ' << i << '\n';
	}
	
	return 0;
}