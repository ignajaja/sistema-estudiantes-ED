#pragma once
#include <iostream>
#include <string>
#include "colaSolicitudes.h"
#include "listaEstudiantes.h"
#include "utiles.h"

using namespace std;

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

void mostrarMenuSoli(ColaSolicitudes& cola, ListaEstudiantes& lista){
    bool flag_entra = false;
    int entrada;
    int carProvisional;

    do
    {
        flag_entra = false;
        cout << "Menu de solicitudes." << endl;
        cout << " 1. Nueva solicitud\n 2. Atender siguiente\n 3. Mostrar solicitud del frente\n 4. Mostrar todas las solicitudes\n 5. Contar solicitudes\n (Otro número) Volver" << endl;
        cout << "Ingrese su opción: ";
        cin >> entrada;
        switch (entrada)
        {
        case 1:{
            flag_entra = true;
            cout << "Ingrese su carné: ";
            cin >> carProvisional;
            if(!lista.buscarPorCarne(carProvisional)){
                cout << "No se ha encontrado el carné del estudiante." << endl;
                break;
            }
            TipoSolicitud tipo = pedirTipoSolicitud();
            string desc;
            cout << "Descripción: ";
            cin >> desc;
            cola.encolar(carProvisional, tipo, desc, obtenerTimestamp());
            cout << "Solicitud ingresada." << endl;
            break;
        }
        case 2:{
            flag_entra = true;
            cola.atenderSiguiente();
            break;
        }
        case 3:{
            flag_entra = true;
            cout << "Al frente en la cola";
            cola.mostrarFrente();
            break;
        }
        case 4:{
            flag_entra = true;
            cola.mostrarTodas();
            break;
        }
        case 5:{
            flag_entra = true;
            cout << "Cantidad de solicitudes: ";
            cola.cantidadPendientes();
            break;
        }
        
        }
    } while (flag_entra == true);
    

}