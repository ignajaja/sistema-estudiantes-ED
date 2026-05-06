#pragma once
#include <string>
#include <ctime>
#include <iostream>
#include "estudiante.h"

using namespace std;

// este archivo de utiles va a tener varias funciones que nos van a ayudar con simples tareas que, principalmente, nos van a ayudar a hacer este programa más cómodo a la vista

string obtenerTimestamp();

string obtenerTimestamp(){
    time_t tiempo = time(nullptr);
    return to_string(tiempo);

}

static Estudiante pedirDatosEstudiante(int car = -1){
    Estudiante est;
    int carne;
    string nombre;
    string correo;
    if (car == -1){
        cout << "Ingrese su carné: "; cin >> carne;
    } else {
        carne = car;
    }
    est.setCarne(carne);
    cout << "Ingrese su nombre: ";
    cin.ignore();
    getline(cin, nombre);
    est.setNombre(nombre);
    cout << "Ingrese su correo: ";
    getline(cin, correo);
    est.setCorreo(correo);

    return est;
}   

static TipoNodo pedirTipo(){
    int tipo;
    cout << "Ingrese el tipo de nodo que es" << endl;
    cout << " 1. Unidad\n 2. Tema\n 3. Subtema\n 4. Recurso\n 5. Actividad" << endl;
    cin >> tipo;
    switch (tipo)
    {
    case 1:{return TipoNodo::UNIDAD;}
    case 2:{return TipoNodo::TEMA;}
    case 3:{return TipoNodo::SUBTEMA;}
    case 4:{return TipoNodo::RECURSO;}
    default:{return TipoNodo::ACTIVIDAD;}
    }
}

static TipoSolicitud pedirTipoSolicitud(){
    int entradaTipo;
    cout << "Tipo de solicitud\n 1. Reporte de error (alta prioridad)\n 2. Habilitación de recurso (alta prioridad)\n 3. Revisión de tarea\n 4. Consulta académica" << endl;
    cin >> entradaTipo;
    switch (entradaTipo)
    {
    case 1:{return TipoSolicitud::REPORTE_ERROR;}
    case 2:{return TipoSolicitud::HABILITACION;}
    case 3:{return TipoSolicitud::REVISION_TAREA;}
    default:{return TipoSolicitud::CONSULTA_ACADEMICA;} // se hace default esta para que el switch no nos de errores, de igual manera la "consulta académica" es el tipo más común 
    }
}