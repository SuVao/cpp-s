#pragma once

template <typename T>
Array<T>::Array() : a(NULL), size1(0)
{

}

template <typename T>
Array<T>::~Array() 
{
	delete[] a ;
}

template <typename T>
Array<T>::Array(size_t b) : a(new T[b]), size1((b)) 
{

}

template <typename T>
Array<T>& Array<T>::operator=(const Array& other)
{
	delete[] a;
	size1 = other.size1;
	a = new T[size1];
	for (size_t i = 0; i < other.size1; i++)
		a[i] = other.a[i];
	return *this;
}

template <typename T>
Array<T>::Array(const Array<T>& other) : a(new T[other.size1]), size1(other.size1)
{
	for (size_t i = 0; i < size1; i++)
		a[i] = other.a[i];
}

template <typename T>
T& Array<T>::operator[](std::size_t index)
{
    if (index >= size1)
        throw std::out_of_range("Index out of bounds");
    return a[index];
}

template <typename T>
const T& Array<T>::operator[](std::size_t index) const
{
    if (index >= size())
        throw std::out_of_range("Index out of bounds");
    return a[index];
}

template <typename T>
size_t Array<T>::size() const
{
	return size1;
}