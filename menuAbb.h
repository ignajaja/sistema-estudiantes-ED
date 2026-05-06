#pragma once
#include <iostream>
#include <string>
#include "estudiante.h"
#include "ABBEstudiantes.h"
#include "listaEstudiantes.h"
#include "utiles.h"

using namespace std;

void mostrarMenuAbb(abbEstudiantes& abb, ListaEstudiantes& lista){
    bool flag_entra = false;
    int entrada;

    do
    {
        flag_entra = false;
        cout << "Menú de búsqueda." << endl;
        cout << " 1. Insertar nodo\n 2. Buscar por carné\n 3. Recorrido inorden\n 4. Recorrido preorden\n 5. Recorrido postorden\n 6. Mostrar menor y mayor \n 7. Calcular altura del árbol\n 8. Contar los nodos\n 9. Eliminar un nodo\n (Otro número) Volver" << endl;
        cout << " + Ingrese el número de la opción: ";
        cin >> entrada;

        switch (entrada)
        {
        case 1:{
            flag_entra = true;
            Estudiante nEst = pedirDatosEstudiante();
            abb.insertar(nEst);
            lista.insertar(nEst);
            cout << " - Estudiante insertado con éxito." << endl;
            break;
        }
        case 2:{
            flag_entra = true;
            int carProvisional;
            cout << " + Ingrese el carné que quiere buscar: ";
            cin >> carProvisional;
            Nodoabb* nodoabb = abb.buscar(carProvisional);
            if(nodoabb){
                nodoabb->dato.mostrar();
            } else {
                cout << " ! No se ha encontrado el estudiante." << endl;
            }
            break;
       }

        case 3:{
            flag_entra = true;
            cout << " - Recorrido inorden: " << endl;
            abb.recorridoInorden();
            break;
        }

        case 4:{
            flag_entra = true;
            cout << " - Recorrido preorden: " << endl;
            abb.recorridoPreorden();
            break;
        }

        case 5:{
            flag_entra = true;
            cout << " - Recorrido postorden: " << endl;
            abb.recorridoPostorden();
            break;
        }

        case 6:{
            flag_entra = true;
            cout << " - Máximo: "; 
            abb.mostrarMaximo();
            cout << " - Mínimo: ";
            abb.mostrarMinimo();
            break;
        }

        case 7:{
            flag_entra = true;
            cout << " - Altura del árbol: " << abb.mostrarAltura() << endl;
            break;
        }

        case 8:{
            flag_entra = true;
            cout << " - Cantidad de nodos en el árbol: " << abb.mostrarCantidad() << endl;
            break;
        }
        case 9:{
            flag_entra = true;
            int carProvisional;
            cout << " + Ingrese el carné del estudiante a eliminar: ";
            cin >> carProvisional;
            if(!abb.buscar(carProvisional)){
                cout << " ! No se ha encontrado en el carné" << endl;
                break;
            }
            abb.eliminar(carProvisional);
            lista.eliminar(carProvisional);
            cout << " - El estudiante se ha eliminado del sistema" << endl;
            break;
        }
        }
    } while (flag_entra == true);
}
