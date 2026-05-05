#pragma once
#include <iostream>
#include <string>

using namespace std;

struct Estudiante{

    private: 
        int carne;
        string nombre;
        string correo;

    public:
        //constructores
        Estudiante() : carne(0), nombre(""), correo("") {}

        Estudiante(int car, string nom, string cor) : carne(car), nombre(nom), correo(cor){}

        // get y set de todo
        int getCarne() const{
            return carne;
        }
        void setCarne(int car){
            carne = car;
        }
        string getNombre() const{
            return nombre;
        }
        void setNombre(string nom){
            nombre = nom;
        }
        string getCorreo() const{
            return correo;
        }
        void setCorreo(string cor){
            correo = cor;
        }

        // mostrar para pruebas
        void mostrar() const{
            cout << "carné: " << carne << endl;
            cout << "Nombre: " << nombre << endl;
            cout << "correo: " << correo << endl;
        }
};