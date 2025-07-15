
#pragma once

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <stack>
#include <string>
#include <cctype>
#include <climits>
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <iomanip>
#include <exception>
#include <list>
#include <deque>
#include <sys/time.h>

class PmergeMe
{
private:
	std::deque<int> ola;
	timeval start, end;
	double elapsed;
public:
	PmergeMe(char **av, int ac);
	~PmergeMe();
	PmergeMe();
	void parsing(int ac, char **av);
	void Stop();
	template<typename T>
	void insertionMerge(T a, T b);
};


#endif