#include <iostream>

int main()
{
    int N, M;
	std::cin >> N >> M;
	
	for (int i = 0; i < N; ++i)
	{
		int s, e;
		std::cin >> s >> e;
	}
	
	double answer = 0;
	for (int i = 0; i < M; ++i)
	{
		int t, p;
		std::cin >> t >> p;
		answer += static_cast<double>(p) / N;
	}
	
	std::cout << answer;
	
	return 0;
}