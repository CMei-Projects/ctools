#include "../include/ctools.hpp"

int main()
{
    while(1)
    {
        if(ctools::yesorno() == ctools::enums::yesno::N) break;
    }
    return 0;
}