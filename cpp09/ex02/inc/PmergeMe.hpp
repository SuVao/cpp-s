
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
#include <vector>
#include <deque>
#include <sys/time.h>
#include <iomanip>

class PmergeMe
{
private:
	std::deque<int> ola;
	std::vector<int> ola1;
	timeval start1, end1;
	timeval start2, end2;
	double elapsed1, elapsed2;
public:
	PmergeMe();
	PmergeMe(const PmergeMe& other);
	PmergeMe& operator=(const PmergeMe& other);
	PmergeMe(char **av, int ac);
	~PmergeMe();
	PmergeMe();
	bool parsing(int ac, char **av);
	void Stop1();
	void Stop2();
	template<typename T>
	void fordJohnsonSort(T &container);
	bool some_repeat();
};


#endif