
#include "../inc/BitcoinExchange.hpp"
#include <string>

BitcoinExchange::BitcoinExchange() : a() {}

BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::Inserting(const std::string& date, double& valeu)
{
	a[date] = valeu;
}

void BitcoinExchange::Print()
{
	for (std::map<std::string, double>::iterator it = a.begin(); it != a.end(); ++it)
		std::cout << it->first << " => " << it->second << '\n';
}

double BitcoinExchange::search_and_multiple(double val, std::string date)
{
	std::map<std::string, double>::iterator it = a.lower_bound(date);
	std::string date1 = it->first;

	if (!checking_date(date1))
		return -1;
	if (it != a.end() && it->first == date)
		return it->second * val;
	if (it != a.begin())
	{
		--it;
		return it->second * val;
	}
	return 0; 
}


int BitcoinExchange::to_int(const std::string &str)
{
    std::stringstream ss(str);
    int num;
    ss >> num;
    return num;
}

bool BitcoinExchange::checking_date(std::string date)
{
	if (date.size() < 10)
		return true;
	int year = to_int(date.substr(0, 4));
    int month = to_int(date.substr(4, 2));
    int day = to_int(date.substr(2, 2)); 
	
    // Verifica se o mês é válido
    if (month < 1 || month > 12)
        return false;

    // Verifica se o dia é válido em geral
    if (day < 1)
        return false;

    int days_in_month;

    switch (month)
    {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            days_in_month = 31;
            break;
        case 4: case 6: case 9: case 11:
            days_in_month = 30;
            break;
        case 2:
            // Verifica ano bissexto
            if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
                days_in_month = 29;
            else
                days_in_month = 28;
            break;
        default:
            return false;
    }

    // Verifica se o dia não excede o limite do mês
    return day <= days_in_month;
}