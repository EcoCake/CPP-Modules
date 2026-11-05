#include "PmergeMe.hpp"

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

long PmergeMe::_comparisons = 0;

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(const PmergeMe& other) : _vec(other._vec), _deq(other._deq)
{
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
	if (this != &other)
	{
		this->_vec = other._vec;
		this->_deq = other._deq;
	}
	return *this;
}

PmergeMe::~PmergeMe()
{
}

//every comparison between 2 numbers goes through here so we can count them
bool PmergeMe::lessThan(int a, int b)
{
	_comparisons++;
	return a < b;
}

long PmergeMe::getComparisons()
{
	return _comparisons;
}

void PmergeMe::resetComparisons()
{
	_comparisons = 0;
}

int PmergeMe::toInt(const std::string& token)
{
	//only digits, so "-1" "+3" "abc" "4.2" are all errors
	for (size_t i = 0; i < token.length(); i++)
	{
		if (!std::isdigit(token[i]))
			throw std::runtime_error("Error");
	}

	//strtol gives a long so we can see if its too big for an int
	//if its too big even for a long strtol gives LONG_MAX so thats caught too
	//0 is not positive so its an error too ("0", "000" ...)
	long val = std::strtol(token.c_str(), NULL, 10);
	if (val == 0 || val > INT_MAX)
		throw std::runtime_error("Error");

	return static_cast<int>(val);
}

//every argv gets split by spaces like in rpn so ./PmergeMe "3 5 9" works too
void PmergeMe::fillVector(int argc, char** argv)
{
	_vec.clear();
	for (int i = 1; i < argc; i++)
	{
		std::istringstream iss(argv[i]);
		std::string token;
		while (iss >> token)
			_vec.push_back(toInt(token));
	}
	if (_vec.empty())
		throw std::runtime_error("Error");
}

void PmergeMe::fillDeque(int argc, char** argv)
{
	_deq.clear();
	for (int i = 1; i < argc; i++)
	{
		std::istringstream iss(argv[i]);
		std::string token;
		while (iss >> token)
			_deq.push_back(toInt(token));
	}
	if (_deq.empty())
		throw std::runtime_error("Error");
}

//index of the last number of element i
//the last number is always the biggest one so thats the one we compare
//ex: elemSize 4 -> element 0 is arr[0..3] so its last number is arr[3]
static size_t lastOf(size_t i, size_t elemSize)
{
	return (i + 1) * elemSize - 1;
}

size_t PmergeMe::binarySearchVector(const std::vector<int>& arr,
	const std::vector<size_t>& sortedLine, size_t end, int value)
{
	size_t low = 0;
	size_t high = end;

	while (low < high)
	{
		size_t mid = (low + high) / 2;
		if (lessThan(value, arr[sortedLine[mid]]))
			high = mid; //go left
		else
			low = mid + 1; //go right
	}
	return low;
}

size_t PmergeMe::binarySearchDeque(const std::deque<int>& arr,
	const std::deque<size_t>& sortedLine, size_t end, int value)
{
	size_t low = 0;
	size_t high = end;

	while (low < high)
	{
		size_t mid = (low + high) / 2;
		if (lessThan(value, arr[sortedLine[mid]]))
			high = mid;
		else
			low = mid + 1;
	}
	return low;
}

void PmergeMe::sortVector(std::vector<int>& arr, size_t elemSize)
{
	size_t elemCount = arr.size() / elemSize;

	//less than 2 elements -> nothing to pair, recursion stops
	if (elemCount < 2)
		return;

	//1: pair the elements and swap them so the smaller one (b) is left and the bigger one (a) is right
	//we swap the whole element not just 1 number so the numbers that belong together stay together
	for (size_t i = 0; i + 1 < elemCount; i += 2)
	{
		size_t left = i * elemSize;
		size_t right = left + elemSize;
		if (lessThan(arr[lastOf(i + 1, elemSize)], arr[lastOf(i, elemSize)]))
			std::swap_ranges(arr.begin() + left, arr.begin() + right, arr.begin() + right);
	}

	//every pair is now 1 element twice as big, sort those the same way
	//when this comes back the pairs are sorted by their a
	sortVector(arr, elemSize * 2);

	//2: arr looks like b1 a1 b2 a2 b3 a3 ... (odd b) (leftovers)
	//sortedLine = b1 a1 a2 a3 ...  b1 < a1 so b1 can go in without comparing
	//waiting    = b2 b3 ... (odd b), the ones that still hafta get into the line
	//sortedLine and waiting dont store numbers but the index of the last number of each element in arr
	//partnerOf[i] = the a of waiting[i] (its partner), the odd b has no partner so it gets noPartner
	const size_t noPartner = arr.size();
	std::vector<size_t> sortedLine;
	std::vector<size_t> waiting;
	std::vector<size_t> partnerOf;

	sortedLine.push_back(lastOf(0, elemSize));
	sortedLine.push_back(lastOf(1, elemSize));
	for (size_t i = 2; i < elemCount; i++)
	{
		if (i % 2 == 1)
			sortedLine.push_back(lastOf(i, elemSize));
		else
		{
			waiting.push_back(lastOf(i, elemSize));
			if (i + 1 < elemCount)
				partnerOf.push_back(lastOf(i + 1, elemSize));
			else
				partnerOf.push_back(noPartner);
		}
	}

	//3: put the waiting ones into sortedLine in jacobsthal order: b3 b2, b5 b4, b11 b10 ... b6, ...
	//if the last batch isnt full we start from the last b we have and still go backwards
	//waiting[0] is b2 so bK is waiting[K - 2]
	size_t lastB = waiting.size() + 1;
	size_t prevJacob = 1;
	size_t jacob = 3;

	while (prevJacob < lastB)
	{
		for (size_t k = std::min(jacob, lastB); k > prevJacob; k--)
		{
			//bK is smaller than its partner so we only search sortedLine up to its partner
			//find just looks for the index, no numbers compared. noPartner isnt found -> search the whole line
			size_t end = std::find(sortedLine.begin(), sortedLine.end(), partnerOf[k - 2]) - sortedLine.begin();
			size_t pos = binarySearchVector(arr, sortedLine, end, arr[waiting[k - 2]]);
			sortedLine.insert(sortedLine.begin() + pos, waiting[k - 2]);
		}
		size_t next = jacob + 2 * prevJacob;
		prevJacob = jacob;
		jacob = next;
	}

	//step 4: sortedLine is done, copy the whole elements back in that order + the leftovers at the end
	std::vector<int> result;
	result.reserve(arr.size());
	for (size_t i = 0; i < sortedLine.size(); i++)
		result.insert(result.end(), arr.begin() + sortedLine[i] + 1 - elemSize, arr.begin() + sortedLine[i] + 1);
	result.insert(result.end(), arr.begin() + elemCount * elemSize, arr.end());

	arr = result;
}

//same as sortVector just with deques everywhere
void PmergeMe::sortDeque(std::deque<int>& arr, size_t elemSize)
{
	size_t elemCount = arr.size() / elemSize;

	if (elemCount < 2)
		return;

	//1: b left a right
	for (size_t i = 0; i + 1 < elemCount; i += 2)
	{
		size_t left = i * elemSize;
		size_t right = left + elemSize;
		if (lessThan(arr[lastOf(i + 1, elemSize)], arr[lastOf(i, elemSize)]))
			std::swap_ranges(arr.begin() + left, arr.begin() + right, arr.begin() + right);
	}

	sortDeque(arr, elemSize * 2);

	//2: sortedLine = b1 a1 a2 ...  waiting = b2 b3 ... (odd b)
	const size_t noPartner = arr.size();
	std::deque<size_t> sortedLine;
	std::deque<size_t> waiting;
	std::deque<size_t> partnerOf;

	sortedLine.push_back(lastOf(0, elemSize));
	sortedLine.push_back(lastOf(1, elemSize));
	for (size_t i = 2; i < elemCount; i++)
	{
		if (i % 2 == 1)
			sortedLine.push_back(lastOf(i, elemSize));
		else
		{
			waiting.push_back(lastOf(i, elemSize));
			if (i + 1 < elemCount)
				partnerOf.push_back(lastOf(i + 1, elemSize));
			else
				partnerOf.push_back(noPartner);
		}
	}

	//3: jacobsthal order, search only up to the partner
	size_t lastB = waiting.size() + 1;
	size_t prevJacob = 1;
	size_t jacob = 3;

	while (prevJacob < lastB)
	{
		for (size_t k = std::min(jacob, lastB); k > prevJacob; k--)
		{
			size_t end = std::find(sortedLine.begin(), sortedLine.end(), partnerOf[k - 2]) - sortedLine.begin();
			size_t pos = binarySearchDeque(arr, sortedLine, end, arr[waiting[k - 2]]);
			sortedLine.insert(sortedLine.begin() + pos, waiting[k - 2]);
		}
		size_t next = jacob + 2 * prevJacob;
		prevJacob = jacob;
		jacob = next;
	}

	//4: copy back
	std::deque<int> result;
	for (size_t i = 0; i < sortedLine.size(); i++)
		result.insert(result.end(), arr.begin() + sortedLine[i] + 1 - elemSize, arr.begin() + sortedLine[i] + 1);
	result.insert(result.end(), arr.begin() + elemCount * elemSize, arr.end());

	arr = result;
}

//clock gives ticks, CLOCKS_PER_SEC ticks = 1 sec
static double toUs(std::clock_t ticks)
{
	return static_cast<double>(ticks) * 1000000.0 / CLOCKS_PER_SEC;
}

void PmergeMe::run(int argc, char** argv)
{
	//the subject wants the time of the data management + the sort
	//so we time filling the container too, but not the printing of Before
	std::clock_t start = std::clock();
	fillVector(argc, argv);
	std::clock_t fillEnd = std::clock();

	std::cout << "Before: ";
	for (size_t i = 0; i < _vec.size(); i++)
		std::cout << _vec[i] << " ";
	std::cout << std::endl;

	std::clock_t sortStart = std::clock();
	sortVector(_vec, 1);
	std::clock_t end = std::clock();
	double vecTime = toUs((fillEnd - start) + (end - sortStart));

	start = std::clock();
	fillDeque(argc, argv);
	sortDeque(_deq, 1);
	end = std::clock();
	double deqTime = toUs(end - start);

	std::cout << "After: ";
	for (size_t i = 0; i < _vec.size(); i++)
		std::cout << _vec[i] << " ";
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << _vec.size()
			  << " elements with std::vector : " << vecTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _deq.size()
			  << " elements with std::deque : " << deqTime << " us" << std::endl;
}
