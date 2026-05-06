#pragma once
#include <iostream>
#include <string>
#include "pilaNavegacion.h"
#include "estudiante.h"
#include "utiles.h"

using namespace std;

void mostrarMenuHist(PilaNavegacion& pila) {
    bool flag_entra = false;
    int entrada;

    do{
        flag_entra = false;
        int carne;
        string nombre;
        string tipoAccion;

        EntradaNavegacion ent;
        cout << "Menu de navegación." << endl;
        cout << " 1. Registrar visita\n 2. Mostrar historial\n 3. Retroceder al anterior (Deshace última acción)\n 4. Limpiar historial\n 5. Ver el tope del historial.\n (Otro número) Volver" << endl;
        cout << " + Ingrese el número de la opción: ";
        cin >> entrada;
        switch (entrada)
        {
        case 1:{
            // registrar visita, hacemos un push para ingresar en la pila
            flag_entra = true;
            cout << " - Registro de visista, ingrese sus datos" << endl;
            cout << " + Carne: ";
            cin >> carne;
            cout << " + Nombre: ";
            cin.ignore();
            getline(cin, nombre);
            ent.carne = carne;
            ent.nombreNodo = nombre;
            ent.timestamp = obtenerTimestamp();
            ent.tipoAccion = "Visita";

            pila.push(ent);
            cout << " - Visita registrada." << endl;

            break;
        }

        case 2:{
            flag_entra = true;
            if(pila.estaVacia() == false){
                cout << " - Historial de Navegación: " << endl;
                pila.mostrarHistorial();
            } else {
                cout << " ! El historial está vacío." << endl;
            }
            break;
        }
        
        case 3:{
            flag_entra = true;
            if (pila.estaVacia() == false){
                cout << " - Acción " << pila.peek().tipoAccion << " deshecha." << endl;
                pila.pop();
            } else {
                cout << " ! El historial está vacío." << endl;
            }
            break;
        }

        case 4:{
            flag_entra = true;
            if(pila.estaVacia() == false){
                pila.limpiar();
                cout << " - Se ha limpiado el historial con éxito." << endl;
            } else {
                cout << " ! El historial está vacío." << endl;
            }
            break;
        }

        case 5:{
            flag_entra = true;
            if(pila.estaVacia() == false){
                const EntradaNavegacion& t = pila.peek();
                cout << " - Topa de la pila: " << t.nombreNodo << ", " << t.tipoAccion << ", (" << t.timestamp << ")." << endl;
            } else {
                cout << " ! El historial está vacío." << endl;
            }
            break;
        }
        }
    } while (flag_entra == true);

}