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
        int entrada;
        cout << "Menú guardar estructuras de datos en txt." << endl;
        cout << " 1. Guardar lista de estudiantes\n 2. Guardar árbol de cursos\n 3. Guardar pila de historial\n 4. Guardar cola de solicitudes\n 5. Cargar lista de estudiantes\n 6. Cargar árbol de cursos\n 7. Cargar pila de historial\n 8. Cargar pila de solicitudes\n 9. Guardar todo\n 10. Cargar todo\n (Otro número) Volver" << endl;
        cout << "Ingrese su opción: ";
        cin >> entrada;
        
        switch (entrada)
        {
        case 1:{Guardar::guardarEstudiantes(lista); break;}
        case 2:{Guardar::guardarArbol(arbol); break;}
        case 3:{Guardar::guardarHistorial(pila); break;}
        case 4:{Guardar::guardarSolicitudes(cola); break;}
        case 5:{Guardar::cargarEstudiantes(lista, abb); break;}
        case 6:{Guardar::cargarArbol(arbol); break;}
        case 7:{Guardar::cargarHistorial(pila); break;}
        case 8:{Guardar::cargarSolicitudes(cola); break;}
        case 9:{Guardar::guardarTodo(lista, arbol, pila, cola); break;}
        case 10:{Guardar::cargarTodo(lista, abb, arbol, pila, cola); break;}
        }
    } while (flag_entra == true);
    

}