#pragma once
#include <iostream>
#include <string>
#include "ABBEstudiantes.h"
#include "listaEstudiantes.h"
#include "colaSolicitudes.h"
#include "pilaNavegacion.h"
#include "arbolCurso.h"
#include "Guardartxt.h"

using namespace std;

void mostrarMenuSave(ListaEstudiantes& lista, abbEstudiantes& abb, ArbolCurso& arbol, ColaSolicitudes& cola, PilaNavegacion& pila){
    bool flag_entra = false;
    do
    {
        flag_entra = false;
        int entrada;
        cout << "Menú guardar estructuras de datos en txt." << endl;
        cout << " 1. Guardar lista de estudiantes\n 2. Guardar árbol de cursos\n 3. Guardar pila de historial\n 4. Guardar cola de solicitudes\n 5. Cargar lista de estudiantes\n 6. Cargar árbol de cursos\n 7. Cargar pila de historial\n 8. Cargar pila de solicitudes\n 9. Guardar todo\n 10. Cargar todo\n (Otro número) Volver" << endl;
        cout << " + Ingrese su opción: ";
        cin >> entrada;
        
        switch (entrada)
        {
        case 1:{
            flag_entra = true;
            Guardar::guardarEstudiantes(lista); 
            cout << " - Lista de estudiantes guardada con éxito" << endl;
            break;
        }
        case 2:{
            flag_entra = true;
            Guardar::guardarArbol(arbol); 
            cout << " - Árbol de cursos guardado con éxito" << endl;
            break;
        }
        case 3:{
            flag_entra = true;
            Guardar::guardarHistorial(pila); 
            cout << " - Pila de historial guardada con éxito" << endl;
            break;
        }
        case 4:{
            flag_entra = true;
            Guardar::guardarSolicitudes(cola); 
            cout << " - Cola de solicitudes guardada con éxito" << endl;
            break;
        }
        case 5:{
            flag_entra = true;
            Guardar::cargarEstudiantes(lista, abb); 
            cout << " - Lista de estudiantes cargada con éxito" << endl;
            break;
        }
        case 6:{
            flag_entra = true;
            Guardar::cargarArbol(arbol); 
            cout << " - Árbol de cursos cargado con éxito" << endl;
            break;
        }
        case 7:{
            flag_entra = true;
            Guardar::cargarHistorial(pila); 
            cout << " - Pila de historila cargada con éxito" << endl;
            break;
        }
        case 8:{
            flag_entra = true;
            Guardar::cargarSolicitudes(cola); 
            cout << " - Cola de solicitudes cargada con éxito" << endl;
            break;
        }
        case 9:{
            flag_entra = true;
            Guardar::guardarTodo(lista, arbol, pila, cola); 
            cout << " - Todas las estructuras de datos han sido guardadas con éxito" << endl;
            break;
        }
        case 10:{
            flag_entra = true;
            Guardar::cargarTodo(lista, abb, arbol, pila, cola); 
            cout << " - Todas las estructuras de datos han sido cargadas con éxito" << endl;
            break;
        }
        }
    } while (flag_entra == true);
    

}