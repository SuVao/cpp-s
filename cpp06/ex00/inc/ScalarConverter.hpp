

#pragma once 

#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <string>
#include <iostream>
#include <cstdlib>
#include <limits>
#include <climits>
#include <iomanip>
#include <exception>

class ScalarConverter
{
private:
    const std::string type1;
    ScalarConverter();
    ScalarConverter(const std::string& a);
    int getChar();
    bool is_char();
    float getFloat();
    bool is_float();
    double getDouble();
    bool is_double();
    bool is_pseudo();
    void Display_pseudo();
    int  getInt();
    bool limits();
    bool is_int();
public:
    static void    convert(const std::string& literal);
    ~ScalarConverter();
	class out_of_range : virtual public std::exception
	{
		virtual const char* what() const throw()
		{
			return "Int out of bounds";
		}
	};

};


#endif