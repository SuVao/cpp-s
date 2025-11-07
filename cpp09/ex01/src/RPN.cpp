
#include "../inc/RPN.hpp"

RPN::RPN() : a() {}

RPN::RPN(const RPN& other) : a(other.a) {}

RPN& RPN::operator=(const RPN& other)
{
	if (this != &other)
	{
		a = other.a;
	}
	return *this;
}

bool no_signes(const std::string& s)
{
	int count_s = 0;
	int count_n = 0;
	for (int i = static_cast<int>(s.length()) - 1; i >= 0; i--)
	{
    	if (isdigit(s[i]))
    	{
    	    count_n++;
    	    while (i >= 0 && isdigit(s[i]))
    	        i--;
    	}
    	if (i >= 0 && (s[i] == '-' || s[i] == '+' || s[i] == '*' || s[i] == '/'))
    	    count_s++;
	}
	if (count_s != count_n - 1)
		return false;
	for (size_t i = 0; i < s.length(); i++)
	{
		if (i >= 0 && (s[i] == '-' || s[i] == '+' || s[i] == '*' || s[i] == '/'))
			return true;
	}
	return false;
}


RPN::RPN(std::string str)
{
	if (!no_signes(str))
	{
		std::cerr << "Error\n";
		return ;
	}
	if (str.length() > 1)
	{
		std::cerr << "Error: number too large!\n";
		return ;
	}
	for (size_t i = 0; i < str.length();i++)
	{
		if (std::isspace(str[i]))
    		continue;
		if (isdigit(str[i]))
		{
			int val1 = str[i] - '0';
			if (val1 > 9)
			{
				std::cerr << "Error: number too large!\n";
				return ;
			}
			std::string val;
			while (isdigit(str[i]) && !std::isspace(str[i]))
			{
				val += str[i];
				i++;
			}
			std::stringstream ss(val);
			int val1;
			ss >> val1;
			a.push(val1);
		}
		if (str[i] == '+')
		{
			if (a.size() < 2)
			{
				std::cerr << "Error\n";
				return ;
			}
			int top1 = a.top();
			a.pop();
			int top2 = a.top();
			a.pop();
			a.push(some(top2, top1));
		}
		else if (str[i] == '-')
		{
			if (a.size() < 2)
			{
				std::cerr << "Error\n";
				return ;
			}
			int top1 = a.top();
			a.pop();
			int top2 = a.top();
			a.pop();
			a.push(less(top2, top1));
		}
		else if (str[i] == '*')
		{
			if (a.size() < 2)
			{
				std::cerr << "Error\n";
				return ;
			}
			int top1 = a.top();
			a.pop();
			int top2 = a.top();
			a.pop();
			a.push(multiply(top2, top1));
		}
		else if (str[i] == '/')
		{
			if (a.size() < 2)
			{
				std::cerr << "Error\n";
				return ;
			}
			int top1 = a.top();
			if (top1 == 0)
			{
				std::cerr << "Division by 0!\n";
				return;
			}
			a.pop();
			int top2 = a.top();
			a.pop();
			a.push(division(top2, top1));
		}
	}
	if (a.size() == 1)
		std::cout << a.top() << '\n';
}

RPN::~RPN() {}

int RPN::multiply(int nb, int nb2)
{
	int res = nb * nb2;
	return res;
}

int RPN::some(int nb, int nb2)
{
	int res = nb + nb2;
	return res;
}

int RPN::division(int nb,int nb2)
{
	int res = nb / nb2;
	return res;
}

int RPN::less(int nb, int nb2)
{
	int res = nb - nb2;
	return res;
}