#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
	int N, M;
	std::cin >> N >> M;
	
	std::vector<bool> busy(1000001, false);
	
	auto take = [&](int from, int to)
	{
		for (int t = from; t < to; ++t)
		{
			if (!busy[t])
			{
				busy[t] = true;
				return t;
			}
		}
		return -1;
	};
	
	int coffee_from = 0;
	int togi_from = 0;
	for (int i = 0; i < N; ++i)
	{
		int arrive;
		std::cin >> arrive;
		busy[arrive] = true;
		
		int coffee = take(std::max(coffee_from, arrive - M), arrive);
		int togi = take(togi_from, arrive);
		if (coffee < 0 || togi < 0)
		{
			std::cout << "fail";
			return 0;
		}
		
		coffee_from = coffee;
		togi_from = togi;
	}
	
	std::cout << "success";
	
	return 0;
}