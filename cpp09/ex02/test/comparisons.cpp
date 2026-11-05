// NOT part of the real program, just to check its really ford johnson
// run from ex02:
// c++ -std=c++98 -Wall -Wextra -Werror test/comparisons.cpp PmergeMe.cpp -o comparisons && ./comparisons

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../PmergeMe.hpp"

//max comparisons of ford johnson for n numbers
//F(n) = sum of ceil(log2(3k / 4)) for k = 1..n
//ceil(log2(3k / 4)) = smallest t where 2^t >= 3k / 4 -> 4 * 2^t >= 3k, no floats needed
static long maxComparisons(int n)
{
	long total = 0;
	for (long k = 1; k <= n; k++)
	{
		long t = 0;
		while (4 * (1L << t) < 3 * k)
			t++;
		total += t;
	}
	return total;
}

//sorts n random numbers with the real run() and gives back the comparisons of 1 sort
static long countComparisons(int n)
{
	std::vector<std::string> args;
	args.push_back("PmergeMe");
	for (int i = 0; i < n; i++)
	{
		std::ostringstream oss;
		oss << std::rand() % 1000 + 1; //small range so we get duplicates, +1 so we never get 0
		args.push_back(oss.str());
	}

	std::vector<char*> argv;
	for (size_t i = 0; i < args.size(); i++)
		argv.push_back(&args[i][0]);

	//turn off cout so Before After and the times dont get printed
	std::streambuf* old = std::cout.rdbuf(0);
	PmergeMe sorter;
	PmergeMe::resetComparisons();
	sorter.run(static_cast<int>(argv.size()), &argv[0]);
	std::cout.rdbuf(old);

	//run() sorts twice (vector and deque) so we divide by 2
	return PmergeMe::getComparisons() / 2;
}

int main()
{
	std::srand(42);
	bool ok = true;

	for (int n = 1; n <= 3000; n++)
	{
		//small sizes get lots of tries, big ones less so it doesnt take forever
		int tries = 5;
		if (n <= 21)
			tries = 10000;
		else if (n <= 100)
			tries = 500;
		else if (n % 100 != 0)
			continue; //above 100 only every 100th size

		long worst = 0;
		for (int t = 0; t < tries; t++)
			worst = std::max(worst, countComparisons(n));

		if (worst > maxComparisons(n))
		{
			std::cout << "n = " << n << " worst = " << worst << " max = " << maxComparisons(n) << " KO" << std::endl;
			ok = false;
		}
		else if (n <= 21 || n % 500 == 0)
			std::cout << "n = " << n << " worst = " << worst << " max = " << maxComparisons(n) << std::endl;
	}

	if (ok)
		std::cout << "OK" << std::endl;
	else
		std::cout << "KO" << std::endl;
	return !ok;
}
