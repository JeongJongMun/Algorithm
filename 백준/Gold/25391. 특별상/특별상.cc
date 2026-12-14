#include <algorithm>
#include <iostream>
#include <vector>

struct score
{
	int64_t a;
	int64_t b;
	int a_rank;
	int b_rank;
};

int main()
{
	int N, M, K;
	std::cin >> N >> M >> K;
	
	std::vector<score> scores;
	for (int i = 0; i < N; ++i)
	{
		score s;
		std::cin >> s.a >> s.b;
		scores.emplace_back(s);
	}
	
	std::sort(scores.begin(), scores.end(), [](const auto& l, const auto& r)
	{
		return l.b > r.b;
	});
	
	for (int i = 0; i < scores.size(); ++i)
	{
		scores[i].b_rank = i;
	}
	
	std::sort(scores.begin(), scores.end(), [](const auto& l, const auto& r)
	{
		return l.a > r.a;
	});

	for (int i = 0; i < scores.size(); ++i)
	{
		scores[i].a_rank = i;
	}
	
	int64_t answer = 0;
	int left_M = M;
	for (const auto& s : scores)
	{
		if (s.b_rank < K)
		{
			answer += s.a;
			continue;
		}
		
		if (s.a_rank < M + K && left_M > 0)
		{
			answer += s.a;
			left_M--;
		}
	}
	
	std::cout << answer;
	
	return 0;
}