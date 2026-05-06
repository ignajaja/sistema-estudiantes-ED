#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "arbolCurso.h"
#include "utiles.h"

using namespace std;

void mostrarMenuCurs(ArbolCurso& arbol){
    bool flag_entra = false;
    int entrada;
    
    do
    {
        flag_entra = false;
        cout << "Menú control de cursos." << endl;
        cout << " 1. Crear un curso\n 2. Agregar hijo\n 3. Eliminar nodo hoja\n 4. Mostrar árbol completo\n 5. Buscar por nombre\n 6. Mostrar nivel del nodo\n 7. Contar descendientes\n 8. Calcular altura de un nodo\n 9. Mostrar todos los nodos hoja\n 10. Mostrar toda la ruta desde la raíz\n (Otro número) Volver" << endl;
        cout << " + Ingrese su opción: ";
        cin >> entrada;

        switch (entrada)
        {
        case 1:{
            flag_entra = true;
            if(!arbol.estaVacio()){
                cout << " ! Ya existe un curso, no se puede crear otro" << endl;
                break;
            }
            string nomCurso;
            string desCurso;
            cout << " + Ingrese el nombre del curso: ";
            cin.ignore();
            getline(cin, nomCurso);
            cout << " + Ingrese una descripción del curso: ";
            getline(cin, desCurso);
            arbol.crearCurso(nomCurso, desCurso);
            cout << " - Curso creado con éxito." << endl;
            break;
        }
        case 2:{
            flag_entra = true;
            if(arbol.estaVacio()){
                cout << " ! El árbol está vacío." << endl;
                break;
            }
            string padre; 
            string nombre; 
            string desc; 
            cout << " + Ingrese el padre de el nodo: " << endl;
            cin.ignore();
            getline(cin, padre);
            cout << " + Ingrese el nombre del nodo: " << endl;
            getline(cin, nombre);
            cout << " + Ingrese una descripción de el nodo: ";
            getline(cin, desc);

            TipoNodo tipo = pedirTipo();

            if(arbol.agregarHijo(padre, nombre, tipo, desc)){
                cout << " - Se ha agregado el nodo hijo." << endl;
            } else {
                cout << " ! No se ha encontrado el padre del nodo" << endl;
            }
            break;
        }

        case 3:{
            flag_entra = true;
            if(arbol.estaVacio()){
                cout << " ! El árbol está vacío." << endl;
                break;
            }
            string nombre;
            cout << " + Ingrese el nombre de el nodo a eliminar: ";
            cin.ignore();
            getline(cin, nombre);
            NodoCurso* nodo = arbol.buscar(nombre);
            if(!nodo){
                cout << " ! Nodo no encontrado." << endl;
                break;
            }
            if(!nodo->esHoja()){
                cout << " ! No se puede eliminar nodos que no sean hojas" << endl;
                break;
            }
            arbol.eliminarHoja(nombre);
            cout << " - Nodo eliminado con éxito." << endl;
            break;
        }

        case 4:{
            flag_entra = true;
            if(arbol.estaVacio()){
                cout << " ! El árbol está vacío." << endl;
                break;
            }
            cout << " - Árbol completo." << endl;
            arbol.mostrar();
            break;
        }

        case 5:{
            flag_entra = true;
            if(arbol.estaVacio()){
                cout << "El árbol está vacío." << endl;
                break;
            }
            string nombre;
            cout << " + Ingrese el nombre del nodo que quiera buscar: ";
            cin.ignore();
            getline(cin, nombre);
            NodoCurso* nodo = arbol.buscar(nombre);
            if(!nodo){
                cout << "! No se ha encontrado el nombre." << endl;
                break;
            }
            cout << " - Nodo: " << nodo->nombre << ".  Descripción: " << nodo->descripcion << ". Tipo: " << tipoNodoAString(nodo->tipo) << endl;
            break;
        }

        case 6:{
            flag_entra = true;
            if(arbol.estaVacio()){
                cout << " ! El árbol está vacío." << endl;
                break;
            }
            string nombre;
            cout << " + Ingrese el nombre del nodo del que quiera conocer el nivel: ";
            cin.ignore();
            getline(cin, nombre);
            int nivel = arbol.nivelNodo(nombre);
            if (nivel == -1){
                cout << " ! Nodo no encontrado." << endl;
                break;
            }
            cout << " - Nivel: " << nivel << endl;
            break;
        }

        case 7:{
            flag_entra = true;
            if(arbol.estaVacio()){
                cout << " ! El árbol está vacío." << endl;
                break;
            }
            string nombre;
            cout << " + Ingrese el nombre del nodo: ";
            cin.ignore();
            getline(cin, nombre);
            int descendientes = arbol.descendientesNodo(nombre);
            if (descendientes < 0){
                cout << " ! No se ha encontrado el nodo." << endl;
                break;
            }
            cout << " - Descendientes: " << descendientes << endl; 
            break;
        }
        
        case 8:{
            flag_entra = true;
            cout << " - Altura del árbol: " << arbol.altura() << endl;
            break;
        }

        case 9:{
            flag_entra = true;
            if(arbol.estaVacio()){
                cout << " - Árbol está vacío" << endl;
                break;
            }
            cout << " - Todos los nodos hoja" << endl;
            arbol.mostrarHojas();
            break;
        }

        case 10:{
            flag_entra = true;
            string nombre;
            cout << " + Ingrese el nombre del nodo: ";
            cin.ignore();
            getline(cin, nombre);
            if (!arbol.buscar(nombre)){
                cout << " ! No se ha encontrado el nodo." << endl;
                break;
            }
            cout << " - Ruta completa del árbol desde la raíz" << endl;
            arbol.mostrarRuta(nombre);
            break;
        }
        }

    } while (flag_entra == true);
    
}