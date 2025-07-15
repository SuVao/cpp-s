
#include "../inc/PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::~PmergeMe() {}

void PmergeMe::parsing(int ac, char **av)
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
			ola.push_back(static_cast<int>(o));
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
				ola.push_back(static_cast<int>(o));
			}
			else 
				continue;
			if (!std::isdigit(av[1][i]) && !std::isspace(av[1][i]) && av[1][i] != '\0')
			{
				std::cerr << "the arguments are invalid\n";
				return ;
			}
		}
	}
}

PmergeMe::PmergeMe(char **av, int ac)
{
	parsing(ac, av);
	std::cout << "Before: ";
	for (size_t i = 0; i < ola.size(); i++)
		std::cout << ola[i] << ' ';

	gettimeofday(&start, NULL);
	insertionMerge(ola.begin(), ola.end());
	Stop();
	std::cout << "\nAfter: ";
	for (size_t i = 0; i < ola.size(); i++)
		std::cout << ola[i] << ' ';
	std::cout << '\n';
    std::cout << "Duration: (" << elapsed / 0.001 << " us) (" << elapsed << " ms) (" << elapsed / 1000 << " seconds)" << std::endl;
}

template<typename T>
void PmergeMe::insertionMerge(T a, T b)
{
	size_t o = std::distance(a, b);
	if (o < 2)
		return;

	T mid = a;
	std::advance(mid, o / 2);
	insertionMerge(a, mid);
	insertionMerge(mid, b);
	std::inplace_merge(a, mid, b);
}
void PmergeMe::Stop()
{
    gettimeofday(&end, NULL);
    long seconds = end.tv_sec - start.tv_sec;
    long micros = end.tv_usec - start.tv_usec;
    elapsed = seconds * 1000.0 + micros / 1000.0;
}