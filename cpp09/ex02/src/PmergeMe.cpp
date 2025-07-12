
#include "../inc/PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::~PmergeMe() {}

PmergeMe::PmergeMe(char **av, int ac)
{
	if (ac > 2)
	{
		for (int i = 1; av[i]; i++)
		{
			for (int j = 0; av[i][j]; j++)
			{
				if (!std::isdigit(av[i][j]) && !std::isspace(av[i][j]))
				{
					std::cerr << "The arguments are invalid!\n";
					return ;
				}
			}
			std::string p = av[i];
			long o = std::strtol(p.c_str(), NULL, 10);
			if (o > INT_MAX || o < INT_MIN)
			{
				std::cerr << "Value out of int range!\n";
				return ;
			}	
			ola.push(static_cast<int>(o));
			std::cout << "nb: " << ola.top() << '\n';
		}
	}
	else if (ac == 2)
	{
		for (int i = 0; av[1][i]; i++)
		{
			if (std::isdigit(av[1][i]))
			{
				std::string val;
				while (std::isdigit(av[1][i]))
				{
					val = val + av[1][i];
					i++;
				}
				long o = std::strtol(val.c_str(), NULL, 10);
				if (o > INT_MAX || o < INT_MIN)
				{
					std::cerr << "Value out of int range!\n";
					return ;
				}	
				ola.push(static_cast<int>(o));
				std::cout << "nb: " << ola.top() << '\n';
			}
		}
	}
}