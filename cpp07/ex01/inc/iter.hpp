#pragma once 

#ifndef ITER_HPP
#define ITER_HPP

#include <iostream>
#include <string>

/* 
template <typename T>
void print(const T& ele)
{
	std::cout << ele << "\n";
}
 */

template <typename adr, typename len, typename printer>
void iter(adr* adrr, len le, printer a)
{
	for (len i = 0; i < le; i++)
		a(adrr[i]);
}

#endif