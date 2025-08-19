
#include "../inc/iter.hpp"

int main()
{
	std::string phase = "Hello World\n";

	iter(phase.data(), phase.length(), print<char>);
}
