
#include "../inc/Base.hpp"
#include "../inc/C.hpp"
#include "../inc/B.hpp"
#include "../inc/A.hpp"
#include <cstdlib>
#include <ctime>
#include <unistd.h>

Base* generate()
{
    std::srand(std::time(0));
    int i = std::rand() % 3 + 1;
    switch (i)
    {
        case (1): return new A();
        case (2): return new B();
        case (3): return new C();
    }
    return NULL;
}
void identify(Base* p)
{
    if (dynamic_cast<A*>(p))
        std::cout << "A\n";
    else if (dynamic_cast<B*>(p))
        std::cout << "B\n";
    else if (dynamic_cast<C*>(p))
        std::cout << "C\n";
    else
        std::cout << "Unknow\n";
}

void identify(Base& p)
{
    try {
        if (!dynamic_cast<A*>(&p))
            throw Base::bad_cast();
        std::cout << "A\n";
        return;
    } catch (Base::bad_cast&) {}

    try {
        if (!dynamic_cast<B*>(&p))
            throw Base::bad_cast();
        std::cout << "B\n";
        return;
    } catch (Base::bad_cast&) {}

    try {
        if (!dynamic_cast<C*>(&p))
            throw Base::bad_cast();
        std::cout << "C\n";
        return;
    } catch (Base::bad_cast&) {}

    std::cout << "Unknown\n";
}


int main()
{
	for (int i = 0; i < 3; i++)
	{
    	Base* O = generate();
    	identify(*O);
    	identify(O);
    	delete O;
		sleep(1);
	}
}