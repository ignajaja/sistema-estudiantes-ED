#pragma once
#include <string>
#include <ctime>
#include <sstream>
// #include <iomainp>
#include <iostream>
#include <climits>  

using namespace std;

// este archivo de utiles va a tener varias funciones que nos van a ayudar con simples tareas que, principalmente, nos van a ayudar a hacer este programa más cómodo a la vista

string obtenerTimestamp();

string obtenerTimestamp(){
    time_t tiempo = time(nullptr);
    return to_string(tiempo);

}