#pragma once
#include <iostream>
#include <string>
#include "arbolCurso.h"

using namespace std;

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

void mostrarMenuCurs(ArbolCurso& arbol){
    bool flag_entra = false;
    int entrada;
    
    do
    {
        flag_entra = false;
        cout << "Menú control de cursos." << endl;
        cout << " 1. Crear un curso\n 2. Agregar hijo\n 3. Eliminar nodo hoja\n 4. Mostrar árbol completo\n 5. Buscar por nombre\n 6. Mostrar nivel del nodo\n 7. Contar descendientes\n 8. Calcular altura de un nodo\n 9. Mostrar todos los nodos hoja\n 10. Mostrar toda la ruta desde la raíz\n (Otro número) Volver" << endl;
        cout << "Ingrese su opción: ";
        cin >> entrada;

        switch (entrada)
        {
        case 1:{
            flag_entra = true;
            string nomCurso;
            string desCurso;
            cout << "Ingrese el nombre del curso: ";
            cin >> nomCurso;
            cout << "Ingrese una descripción del curso: ";
            cin >> desCurso;
            arbol->crearCurso(nomCurso, desCurso);
            cout << "Curso creado con éxito." << endl;
            break;
        }
        case 2:{
            flag_entra = true;
            if(arbol->estaVacio()){
                cout << "El árbol está vacío." << endl;
                break;
            }
            string padre; 
            string nombre; 
            string desc; 
            cout << "Ingrese el padre de el nodo: " << endl;
            cin >> padre;
            cout << "Ingrese el nombre del nodo: " << endl;
            cin >> nombre;
            cout << "Ingrese una descripción de el nodo: ";
            cin >> desc;

            TipoNodo tipo = pedirTipo();

            arbol->agregarHijo(padre, nombre, tipo, desc);
            cout << "Se ha agregado el nodo hijo." << endl;
            break;
        }

        case 3:{
            flag_entra = true;
            if(arbol->estaVacio()){
                cout << "El árbol está vacío." << endl;
                break;
            }
            string nombre;
            cout << "Ingrese el nombre de el nodo a eliminar: ";
            cin >> nombre;
            if(!arbol->buscar(nombre)){
                cout << "Nodo no encontrado." << endl;
                break;
            }
            arbol->eliminarHoja(nombre);
            cout << "Nodo eliminado con éxito." << endl;
            break;
        }

        case 4:{
            flag_entra = true;
            if(arbol->estaVacio()){
                cout << "El árbol está vacío." << endl;
                break;
            }
            cout << "Árbol completo." << endl;
            arbol->mostrar();
            break;
        }

        case 5:{
            flag_entra = true;
            if(arbol->estaVacio()){
                cout << "El árbol está vacío." << endl;
                break;
            }
            string nombre;
            cout << "Ingrese el nombre del nodo que quiera buscar: ";
            cin >> nombre;
            NodoCurso* nodo = arbol->buscar(nombre);
            break;
        }

        case 6:{
            flag_entra = true;
            if(arbol->estaVacio()){
                cout << "El árbol está vacío." << endl;
                break;
            }
            string nombre;
            cout << "Ingrese el nombre del nodo del que quiera conocer el nivel: ";
            cin >> nombre;
            int nivel = arbol->nivelNodo(nombre);
            if (nivel == -1){
                cout << "Nodo no encontrado." << endl;
                break;
            }
            cout << "Nivel: " << nivel << endl;
            break;
        }

        case 7:{
            flag_entra = true;
            if(arbol->estaVacio()){
                cout << "El árbol está vacío." << endl;
                break;
            }
            string nombre;
            cout << "Ingrese el nombre del nodo: ";
            cin >> nombre;
            int descendientes = arbol->descendientesNodo(nombre);
            if (descendientes < 0){
                cout << "No se ha encontrado el nodo." << endl;
                break;
            }
            cout << "Descendientes: " << descendientes << endl; 
            break;
        }
        
        case 8:{
            flag_entra = true;
            cout << "Altura del árbol: " << arbol->altura() << endl;
            break;
        }

        case 9:{
            flag_entra = true;
            cout << "Todos los nodos hoja" << endl;
            arbol->mostrarHojas();
            break;
        }

        case 10:{
            flag_entra = true;
            string nombre;
            cout << "Ingrese el nombre del nodo: ";
            cin >> nombre;
            if (!arbol->buscar(nombre)){
                cout << "No se ha encontrado el nodo." << endl;
                break;
            }
            cout << "Ruta completa del árbol desde la raíz" << endl;
            arbol->mostrarRuta(nombre);
            break;
        }
        }

    } while (flag_entra == true);
    
}