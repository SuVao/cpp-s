
#include "../inc/PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::~PmergeMe() {}

bool PmergeMe::parsing(int ac, char **av)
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
					return false;
				}
			}
			std::string p = av[i];
			long o = std::strtol(p.c_str(), NULL, 10);
			if (o > INT_MAX || o < INT_MIN)
			{
				std::cerr << "Value out of int range!\n";
				return false;
			}	
			ola.push_back(static_cast<int>(o));
			ola1.push_back(static_cast<int>(o));
			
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
					return false;
				}	
				ola.push_back(static_cast<int>(o));
				ola1.push_back(static_cast<int>(o));
			}
			else 
				continue;
			if (!std::isdigit(av[1][i]) && !std::isspace(av[1][i]) && av[1][i] != '\0')
			{
				std::cerr << "the arguments are invalid\n";
				return false;
			}
		}
	}
	return true;
}

bool PmergeMe::some_repeat()
{
	for (size_t i = 0; i < ola.size(); i++)
	{
		for (size_t j = 0; j < ola.size(); j++)
		{
			if (i == j)
				continue;
			if (ola[i] == ola[j])
				return true;
		}
	}
	return false;
}

PmergeMe::PmergeMe(char **av, int ac)
{
	if (!parsing(ac, av))
		return;
	if (some_repeat())
	{
		std::cerr << "Number repeated!\n";
		return ;
	}
	std::cout << "Before: ";
	for (size_t i = 0; i < ola.size(); i++)
		std::cout << ola[i] << ' ';

	gettimeofday(&start1, NULL);
	fordJohnsonSort(ola);
	Stop1();
	gettimeofday(&start2, NULL);
	fordJohnsonSort(ola1);
	Stop2();

	std::cout << "\nAfter: ";
	for (size_t i = 0; i < ola.size(); i++)
	    std::cout << ola[i] << " ";
	std::cout << "\n";

	std::cout << "Time to process a range of " << ola.size()
	          << " elements with std::deque : " << elapsed1 << " us\n";
	std::cout << "Time to process a range of " << ola1.size()
	          << " elements with std::vector : " << elapsed2 << " us\n";
}



template<typename T>
void  PmergeMe::fordJohnsonSort(T &container)
{
    if (container.size() <= 1)
        return;
    // Formar pares e ordená-los
    T mainChain, pend;
    for (size_t i = 0; i < container.size(); i += 2)
    {
        if (i + 1 < container.size())
        {
            if (container[i] > container[i + 1])
                std::swap(container[i], container[i + 1]);
            mainChain.push_back(container[i + 1]);	// maiores
            pend.push_back(container[i]);			// menores
        }
        else
            mainChain.push_back(container[i]);    // último ímpar
    }
    fordJohnsonSort(mainChain);
    for (size_t i = 0; i < pend.size(); i++)
    {
        typename T::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), pend[i]);
        mainChain.insert(pos, pend[i]);
    }

    std::copy(mainChain.begin(), mainChain.end(), container.begin());
}

void PmergeMe::Stop1()
{
    gettimeofday(&end1, NULL);
    long seconds = end1.tv_sec - start1.tv_sec;
    long micros = end1.tv_usec - start1.tv_usec;
    elapsed1 = seconds * 1000.0 + micros / 1000.0;
}

void PmergeMe::Stop2()
{
    gettimeofday(&end2, NULL);
    long seconds = end2.tv_sec - start2.tv_sec;
    long micros = end2.tv_usec - start2.tv_usec;
    elapsed2 = seconds * 1000.0 + micros / 1000.0;
}