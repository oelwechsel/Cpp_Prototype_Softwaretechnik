#pragma once
#include "Command.h"
#include <iostream>
class StandStillCommand : public Command
{
public:
    ~StandStillCommand() {}
    void Execute() override 
    {
        // Stand still and wait for next move
    }

    void Undo() override 
    {
        // Stand still and wait for next move
    }
};

