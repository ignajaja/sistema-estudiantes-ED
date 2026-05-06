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
#include "menuReportes.h"

// como recomendación, las tildes y demás caracteres especiales no se imprimen de manera correcta en la terminal
// por esto es que se sugiere correr el comando "chcp 65001" antes de correr el programa
// esto lo que hace es cambiar la pagina de códigos activa a UTF-8
// lo que hace que se puedan ver bien los caracteres especiales en la terminal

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
        cout << " 1. Menú Estudiantes\n 2. Menú Cursos\n 3. Menú Solicitudes\n 4. Menú Historial\n 5. Menú ABB\n 6. Menú Guardar y Cargar\n 7. Menu de Reportes\n (Otro caracter) Salir" << endl;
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
        case 7:{
            flag_entra = true;
            mostrarMenuRepo(lista, abb, arbol, pila, cola);
            break;
        }
        }
    } while (flag_entra == true);
    
    return 1;
}