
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
	for (size_t i = 0; i < s.length(); i++)
	{
		if (s[i] == '-' || s[i] == '+' || s[i] == '*' || s[i] == '/')
			return true;
	}
	return false;
}


RPN::RPN(std::string str)
{
	if (!no_signes(str))
	{
		std::cerr << "Error: not enough operandors\n";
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
			a.push(val1);
		}
		if (str[i] == '+')
		{
			if (a.size() < 2)
			{
				std::cerr << "Error: not enough operands\n";
				break;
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
				std::cerr << "Error: not enough operands\n";
				break;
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
				std::cerr << "Error: not enough operands\n";
				break;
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
				std::cerr << "Error: not enough operands\n";
				break;
			}
			int top1 = a.top();
			if (top1 == 0)
			{
				std::cerr << "Division by 0! \n";
				break;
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