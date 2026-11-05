#pragma once

#include <deque>
#include <string>
#include <vector>

class PmergeMe
{
private:
	//map is used in ex00 and stack in ex01 so its vector and deque here
	std::vector<int> _vec;
	std::deque<int> _deq;

	//counts every comparison between 2 numbers, the real program never prints it
	static long _comparisons;
	static bool lessThan(int a, int b);

	//parsing
	static int toInt(const std::string& token);
	void fillVector(int argc, char** argv);
	void fillDeque(int argc, char** argv);

	//elemSize = how many numbers make up 1 element right now (1, 2, 4, 8 ...)
	void sortVector(std::vector<int>& arr, size_t elemSize);
	void sortDeque(std::deque<int>& arr, size_t elemSize);

	//binary search in sortedLine[0, end) for where value has to go
	static size_t binarySearchVector(const std::vector<int>& arr,
		const std::vector<size_t>& sortedLine, size_t end, int value);
	static size_t binarySearchDeque(const std::deque<int>& arr,
		const std::deque<size_t>& sortedLine, size_t end, int value);

public:
	//ocf
	PmergeMe();
	PmergeMe(const PmergeMe& other);
	PmergeMe& operator=(const PmergeMe& other);
	~PmergeMe();

	void run(int argc, char** argv);

	//only for test/comparisons.cpp
	static long getComparisons();
	static void resetComparisons();
};
