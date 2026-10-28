cmake_minimum_required(VERSION 4.3)
project(menuProjet C)

set(CMAKE_C_STANDARD 11)

add_compile_options(-Wall -Wextra)

add_executable(menuProjet
        main.c
        utils.c
        produit.c
        client.c
        commande.c
        statistique.c
        initialisation.c)
