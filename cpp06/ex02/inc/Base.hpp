
#pragma once 

#ifndef BASE_HPP
#define BASE_HPP

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <exception>

class Base
{
public:
    virtual ~Base();

	class bad_cast : std::exception
	{
		virtual const char* what() const throw()
		{
			return "Bad cast!\n";
		}
	};
};

#endif