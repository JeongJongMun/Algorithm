#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
	int N, M;
	std::cin >> N >> M;
	
	std::vector<bool> actions(1000001, false);
	
	int max_customer_arrival_time = 0;
	int last_coffee_pour_time = 0;
	int last_togi_made_time = 0;
	for (int i = 0; i < N; ++i)
	{
		int customer_arrival_time;
		std::cin >> customer_arrival_time;
		actions[customer_arrival_time] = true;
		if (i == 0)
		{
			last_coffee_pour_time = customer_arrival_time - M >= 0 ? customer_arrival_time - M : 0;
		}
		else
		{
			last_coffee_pour_time = std::max(last_coffee_pour_time, customer_arrival_time - M);
		}
		
		max_customer_arrival_time = std::max(max_customer_arrival_time, customer_arrival_time);
		
		bool bSuccessPour = false;
		for (int j = last_coffee_pour_time; j < customer_arrival_time; ++j)
		{
			if (actions[j] == false)
			{
				actions[j] = true;
				bSuccessPour = true;
			}
			
			if (bSuccessPour)
			{
				last_coffee_pour_time = j;
				break;
			}
		}
		
		if (!bSuccessPour)
		{
			std::cout << "fail";
			return 0;
		}
		
		bool bSuccessMade = false;
		for (int j = last_togi_made_time; j < customer_arrival_time; ++j)
		{
			if (actions[j] == false)
			{
				actions[j] = true;
				bSuccessMade = true;
			}
			
			if (bSuccessMade)
			{
				last_togi_made_time = j;
				break;
			}
		}
		
		if (!bSuccessMade)
		{
			std::cout << "fail";
			return 0;
		}
	}
	
	std::cout << "success";
	
	return 0;
}