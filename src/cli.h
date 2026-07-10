#pragma once

#include "llm/model.h"


class CLI
{
public:

    CLI(Model& model);


    void run();


private:

    Model& model;
};