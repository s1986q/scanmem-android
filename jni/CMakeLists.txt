
cmake_minimum_required(VERSION 3.10.2)


project("scanmem")
add_definitions("-std=gnu99 -Wall -O2 -g")
add_executable(
        scanmem 
        commands.c ptrace.c handlers.c list.c 
        maps.c scanmem.c scanroutines.c sets.c
        show_message.c targetmem.c value.c 
        readline.c getline.c menu.c main.c)
