#pragma once

#include <cstddef>	//size_t

// // over load for non const. use when array is mutable and the func modifies the
// // elements.(increment decrement)

// template <typename T>
// void iter(T* array, size_t length, void (*func)(T&))
// {
// 	for (size_t i = 0; i < length; i++)
// 	{
// 		func(array[i]);
// 	}
// }

// // overload fo const (read only) or when the func takes a const
// // reference(printing)

// template <typename T>
// void iter(T* array, size_t length, void (*func)(const T&))
// {
// 	for (size_t i = 0; i < length; i++)
// 	{
// 		func(array[i]);
// 	}
// }

//scratch this

template <typename T, typename Func>
void iter(T* array, size_t length, Func func)
{
	for (size_t i = 0; i < length; i++)
	{
		func(array[i]);
	}
}