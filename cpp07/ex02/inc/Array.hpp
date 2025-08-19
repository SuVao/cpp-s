
#pragma once 

#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <string>
#include <iostream>
#include <exception>


template <typename T>
class Array
{
private:
	T* a;
	size_t size1;
public:
	~Array();
	Array();
	Array(size_t b);
	Array& operator=(const Array& other);
	Array(const Array& other);
	
	
	T& operator[](std::size_t index);
	
	const T& operator[](std::size_t index) const;
	size_t size() const;
};

#include "../src/Array.tpp"
#endif