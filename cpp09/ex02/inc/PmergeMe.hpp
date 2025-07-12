
#pragma once

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <stack>
#include <string>
#include <cctype>
#include <climits>

#include <cstdlib>
#include <limits>
#include <iomanip>
#include <exception>
#include <list>

class PmergeMe
{
private:
	std::stack<int> ola;
	std::list<int>	adeus;
public:
	PmergeMe(char **av, int ac);
	~PmergeMe();
	PmergeMe();
};


#endif