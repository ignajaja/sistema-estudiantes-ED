#include <iostream>
#include "arbolCurso.h"
#include "ABBEstudiantes.h"
#include "pilaNavegacion.h"
#include "colaSolicitudes.h"
#include "listaEstudiantes.h"
#include "menuAbb.h"
#include "menuCursos.h"
#include "menuHistorial.h"
#include "menuEstudiantes.h"
#include "menuSolicitudes.h"
#include "menuGuardar.h"

int main(){ // con el nombre de main para que se a de 4 letras y sea más lindo de leer

    ListaEstudiantes lista;
    abbEstudiantes abb;
    ArbolCurso arbol;
    PilaNavegacion pila;
    ColaSolicitudes cola;

    bool flag_entra = false;
    do
    {
        int entrada;
        flag_entra = false;
        cout << "Sistema de registro de estudiantes\nMenú principal." << endl;
        cout << " 1. Menú Estudiantes\n 2. Menú Cursos\n 3. Menú Solicitudes\n 4. Menú Historial\n 5. Menú ABB\n 6. Menú Guardar y Cargar\n (Otro caracter) Salir" << endl;
        cout << "Ingrese su opción: ";
        cin >> entrada;

        switch (entrada)
        {
        case 1:{
            flag_entra = true;
            mostrarMenuEstu(lista, abb);
            break;}
        case 2:{
            flag_entra = true;
            mostrarMenuCurs(arbol);
            break;
        }
        case 3:{
            flag_entra = true;
            mostrarMenuSoli(cola, lista);
            break;
        }
        case 4:{
            flag_entra = true;
            mostrarMenuHist(pila);
            break;
        }
        case 5:{
            flag_entra = true;
            mostrarMenuAbb(abb, lista);
            break;
        }
        case 6:{
            flag_entra = true;
            mostrarMenuSave(lista, abb, arbol, cola, pila);
            break;
        }
        }
    } while (flag_entra == true);
    
    return 1;
}