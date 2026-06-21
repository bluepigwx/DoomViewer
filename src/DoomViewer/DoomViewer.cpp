#include <iostream>
#include "DoomEngine.h"

int main(int argc, char* argv[])
{
    DoomEngine doom;

    doom.Init(1024, 768);

    doom.Tick();

    doom.Release();

    return 0;
}
