#pragma once 

#ifndef ITER_HPP
#define ITER_HPP

#include <iostream>
#include <string>


template <typename T>
void print(const T& ele);

template <typename adr, typename len, typename printer>
void iter(adr* adrr, len le, printer a);

#include "../src/iter.tpp"

#endif