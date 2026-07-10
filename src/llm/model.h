#pragma once

#include <string>

struct llama_model;
struct llama_context;


class Model
{
public:

    Model();
    ~Model();

    bool load(
        const std::string& path
    );

    void generate(
        const std::string& prompt
    );
    
private:

    llama_model* model;
    llama_context* context;
};