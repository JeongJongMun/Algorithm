#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

int main()
{
	std::string l;
	std::getline(std::cin, l);
	
	std::stringstream ss(l);
	std::vector<int> arr;
	int x;
	while (ss >> x)
	{
		arr.push_back(x);
	}
	
	std::vector<int>::iterator miter = std::max_element(arr.begin(), arr.end());
	bool isInMiddle = miter < arr.end() - 1;
	
	std::cout << (isInMiddle ? (*miter) + 1 : *miter);
	
	return 0;
}