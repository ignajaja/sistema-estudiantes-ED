#pragma once
#include <iostream>
#include <string>
#include "estudiante.h" 
#include "listaEstudiantes.h"
#include "ABBestudiantes.h"

using namespace std;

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
    cout << "Ingrese su nombre: "; cin >> nombre;
    est.setNombre(nombre);
    cout << "Ingrese su correo: "; cin >> correo;
    est.setCorreo(correo);

    return est;
}   

void mostrarMenuEstu(ListaEstudiantes& lista, abbEstudiantes& abb){
    bool flag_entra = false;
    int entrada;
    int carProvisional;
    string varProvisional;

    do{
        flag_entra = false;
        cout << "Menú de estudiantes." << endl;
        cout << " 1. Registrar estudiante\n 2. Modificar estudiante\n 3. Eliminar estudiante\n 4. Mostrar todos los estudiantes\n 5. Buscar estudiante por carné\n 6. Buscar estudiante por nombre\n 7. Buscar estudiante por correo\n (Otro número) Volver." << endl;
        cout << "Ingrese el número de la opción: ";
        cin >> entrada;
        
        switch (entrada)
        {
        case 1:{
            flag_entra = true;
            Estudiante est = pedirDatosEstudiante();
            if(lista.insertar(est)){
                abb.insertar(est);
                cout << "Estudiante insertado en el sistema exitosamente." << endl;
            } else {
                cout << "No se puede repetir el carne de un estudiante" << endl;
            }
            break;
        }

        case 2:{
            flag_entra = true;
            cout << "Ingrese el carné del estudiante que desea modificar: ";
            cin >> carProvisional;
            if(!lista.buscarPorCarne(carProvisional)){
                cout << "No se ha encontrado el estudiante"<< endl;
            } else{
                cout << "Ingrese los nuevos datos del estudiante, el carné no va a cambiar." << endl;
                Estudiante nEst = pedirDatosEstudiante(carProvisional);
                lista.modificar(carProvisional, nEst);
                lista.eliminar(carProvisional);
                lista.insertar(nEst);
                cout << "Estudiante modificado con éxito." << endl;
            }
            break;
        }

        case 3:{
            flag_entra = true;
            cout << "Ingrese el carné del estudiante que desea eliminar: ";
            cin >> carProvisional;
            if(!lista.buscarPorCarne(carProvisional)){
                cout << "No se ha encontrado el estudiante." << endl;
            } else {
                lista.eliminar(carProvisional);
                abb.eliminar(carProvisional);
                cout << "Estudiate eliminado con éxito." << endl;
            }
            break;
        }

        case 4:{
            flag_entra = true;
            cout << "Lista de estudiantes completa: " << endl;
            lista.mostrarTodos();
            break;
        }

        case 5:{
            flag_entra = true;
            cout << "Ingrese el carne del estudiante que quiera buscar: ";
            cin >> carProvisional;
            if(!lista.buscarPorCarne(carProvisional)){
                cout << "No se ha encontrado el estudiante." << endl;
            } else {
                Nodoabb* nodoabb = abb.buscar(carProvisional);
                nodoabb->dato.mostrar();
            }
            break;
        }

        case 6:{
            flag_entra = true;
            cout << "Ingrese el nombre del estudiante que quiera buscar: ";
            cin >> varProvisional;
            if(!lista.buscarPorNombre(varProvisional)){
                cout << "No se ha encontrado el estudiante." << endl;
            } else {
                NodoLista* nodolista = lista.buscarPorNombre(varProvisional);
                nodolista->dato.mostrar();
            }
            break;
        }

        case 7:{
            flag_entra = true;
            cout << "Ingrese el correo del estudiante que quiera buscar: ";
            cin >> varProvisional;
            if(!lista.buscarPorCorreo(varProvisional)){
                cout << "No se ha encontrado el estudiante." << endl;
            } else {
                NodoLista* nodolista = lista.buscarPorCorreo(varProvisional);
                nodolista->dato.mostrar();
            }
            break;
        }
        }

    } while (flag_entra == true);
}
