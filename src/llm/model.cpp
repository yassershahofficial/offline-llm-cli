#include "model.h"

#include <iostream>
#include <vector>
#include <cstring>

#include "llama.h"


Model::Model()
{
    model = nullptr;
    context = nullptr;
}



Model::~Model()
{
    if(context)
    {
        llama_free(context);
    }


    if(model)
    {
        llama_model_free(model);
    }
}



bool Model::load(
    const std::string& path
)
{
    std::cout << "Loading model...\n";


    llama_model_params model_params =
        llama_model_default_params();



    model =
        llama_model_load_from_file(
            path.c_str(),
            model_params
        );


    if(!model)
    {
        std::cerr
            << "Failed to load model\n";

        return false;
    }



    llama_context_params ctx_params =
        llama_context_default_params();


    ctx_params.n_ctx = 4096;



    context =
        llama_init_from_model(
            model,
            ctx_params
        );


    if(!context)
    {
        std::cerr
            << "Failed to create context\n";

        return false;
    }


    std::cout
        << "Model loaded\n";


    return true;
}





void Model::generate(
    const std::string& prompt
)
{
    const llama_vocab* vocab =
        llama_model_get_vocab(model);



    // -------------------------
    // Create chat message
    // -------------------------

    llama_chat_message message;

    message.role = "user";
    message.content = prompt.c_str();



    char formatted[4096];


    int formatted_size =
        llama_chat_apply_template(
            nullptr,
            &message,
            1,
            true,
            formatted,
            sizeof(formatted)
        );



    if(formatted_size < 0)
    {
        std::cerr
            << "Failed to apply chat template\n";

        return;
    }



    std::vector<llama_token> tokens(
        formatted_size + 8
    );



    int n_tokens =
        llama_tokenize(
            vocab,
            formatted,
            formatted_size,
            tokens.data(),
            tokens.size(),
            true,
            false
        );



    if(n_tokens < 0)
    {
        tokens.resize(-n_tokens);


        n_tokens =
            llama_tokenize(
                vocab,
                formatted,
                formatted_size,
                tokens.data(),
                tokens.size(),
                true,
                false
            );
    }



    llama_batch batch =
        llama_batch_get_one(
            tokens.data(),
            n_tokens
        );



    if(llama_decode(context, batch) != 0)
    {
        std::cerr
            << "decode failed\n";

        return;
    }



    llama_sampler* sampler =
        llama_sampler_chain_init(
            llama_sampler_chain_default_params()
        );



    llama_sampler_chain_add(
        sampler,
        llama_sampler_init_greedy()
    );




    for(int i = 0; i < 128; i++)
    {

        llama_token token =
            llama_sampler_sample(
                sampler,
                context,
                -1
            );



        if(token == llama_vocab_eos(vocab))
        {
            break;
        }



        char buffer[256];


        int len =
            llama_token_to_piece(
                vocab,
                token,
                buffer,
                sizeof(buffer),
                0,
                false
            );



        if(len > 0)
        {
            std::cout.write(
                buffer,
                len
            );

            std::cout.flush();
        }



        llama_batch next =
            llama_batch_get_one(
                &token,
                1
            );



        if(llama_decode(context, next) != 0)
        {
            break;
        }
    }



    llama_sampler_free(sampler);
}