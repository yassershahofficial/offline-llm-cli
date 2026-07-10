#include "cli.h"

#include <iostream>
#include <string>


CLI::CLI(Model& model)
    : model(model)
{

}



void CLI::run()
{
    std::string input;


    std::cout
        << "AI CLI\n";

    std::cout
        << "Type 'exit' to quit\n\n";



    while(true)
    {

        std::cout
            << "You: ";


        std::getline(
            std::cin,
            input
        );


        if(input == "exit")
        {
            break;
        }


        if(input.empty())
        {
            continue;
        }



        std::cout
            << "\nAI: ";


        model.generate(input);


        std::cout
            << "\n\n";
    }
}