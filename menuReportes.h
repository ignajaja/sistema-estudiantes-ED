#include <string>
#include <iostream>
#include "arbolCurso.h"
#include "ABBEstudiantes.h"
#include "pilaNavegacion.h"
#include "colaSolicitudes.h"
#include "listaEstudiantes.h"

using namespace std;

void mostrarMenuRepo(ListaEstudiantes& lista, abbEstudiantes& abb, ArbolCurso& arbol, PilaNavegacion& pila, ColaSolicitudes& cola){
    bool flag_entra = false;

    do
    {
        int entrada;
        cout << "Menú de reportes" << endl;
        cout << " 1. Lista completa de estudiantes\n 2. Recorrido de inorden del abb\n 3. Árbol jerárquico completo\n 4. Mostrar historial de navegación\n 5. Solicitudes pendientes\n 6. Cantidad de nodos del abb\n 7. Mostrar la altura del árbol\n 8. Cantidad de estudiantes\n 9. Mostrar menor y mayor carné\n 10. Mostrar todas las hojas" << endl;
        cout << "Ingrese su opción: " ;
        cin >> entrada;

        switch (entrada)
        {
        case 1:{
            cout << "Lista de estudiantes" << endl;
            lista.mostrarTodos();
            break;
        }
        case 2:{
            cout << "Recorrido de inorden" << endl;
            abb.recorridoInorden();
            break;
        }
        case 3:{
            cout << "Árbol por jerarquía" << endl;
            arbol.mostrar();
            break;
        }
        case 4:{
            cout << "Historial de navegación" << endl;
            pila.mostrarHistorial();
            break;
        }
        case 5:{
            cout << "Solicitudes pendientes" << endl;
            cola.mostrarTodas();
            break;
        }
        case 6:{
            cout << "Cantidad de nodos en el abb: "  << abb.mostrarCantidad() << endl;
            break; 
        }
        case 7:{
            cout << "Altura del árbol de cursos: " << arbol.altura() << endl;
            break;
        }
        case 8:{
            cout << "Cantidad de estudiantes: " << lista.cantiadad() << endl;
            break;
        }
        case 9:{
            cout << "Mayor carné: "; 
            abb.mostrarMaximo();
            cout << ". Mínimo carné: ";
            abb.mostrarMinimo();
            break;
        }
        case 10:{
            cout << "Todas las hojas de el árbol de cursos" << endl;
            arbol.mostrarHojas();
            break;
        }
        }
    } while (flag_entra == true);
    

}