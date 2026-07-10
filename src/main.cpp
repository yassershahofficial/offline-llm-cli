#include <iostream>

#include "llama.h"

#include "llm/model.h"
#include "cli.h"



void log_callback(
    enum ggml_log_level level,
    const char* text,
    void*
)
{
    if(level >= GGML_LOG_LEVEL_ERROR)
    {
        fprintf(stderr,"%s",text);
    }
}



int main()
{

    llama_log_set(
        log_callback,
        nullptr
    );


    llama_backend_init();



    Model model;


    if(!model.load(
        "models/coding/qwen2.5-coder-7b/"
        "qwen2.5-coder-7b-instruct-q4_k_m-00001-of-00002.gguf"
    ))
    {
        return 1;
    }



    CLI cli(model);


    cli.run();



    llama_backend_free();


    return 0;
}