#pragma once

//swap
template <typename T>
void swap(T& a, T& b)
{
	T temp = a;
	a = b;
	b = temp;
}

//min
template <typename T>
const T& min(const T& a, const T& b)
{
	if (a < b)
	{
		return a;
	}
	return b;
}

//max
template <typename T>
const T& max(const T& a, const T& b)
{
	if (a > b)
	{
		return a;
	}
	return b;
}