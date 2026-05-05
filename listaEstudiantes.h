#pragma once
#include <iostream>
#include <string>
#include <algorithm> // algorithm para usar transform
#include "estudiante.h"

using namespace std;

struct NodoLista{
    Estudiante dato;
    NodoLista* siguiente;
    NodoLista* anterior;

    NodoLista(Estudiante est) : dato(est), siguiente(nullptr), anterior(nullptr) {}
};

class ListaEstudiantes{
    private:
        NodoLista* cabeza;
        NodoLista* cola;
        int size;

    public:
        ListaEstudiantes() : cabeza(nullptr), cola(nullptr), size(0) {};
        ~ListaEstudiantes();

        bool insertar(const Estudiante& est); // lo hacemos con bool, para devolver falso o true, y la escritura se hace directo en la estructura de datos
        bool eliminar(int carne);
        bool modificar(int carne, Estudiante nuevo);

        NodoLista* buscarPorCarne(int carne) const;
        NodoLista* buscarPorNombre(string nombre) const;
        NodoLista* buscarPorCorreo(string correo) const;

        void mostrarTodos() const;
        int cantiadad() const{
            return size;
        }
        bool estaVacia() const{
            return size == 0;
        }

        NodoLista* getCabeza() const{
            return cabeza;
        }
};

// hacemos esto para estandarizar los string y hacer las comparaciones de esa manera
static string minusculas(const string& s) {
    string r = s;
    transform(r.begin(), r.end(), r.begin(), ::tolower); // ponemos todo en minúsculas
    return r;
}

//constructor
// ListaEstudiantes::ListaEstudiantes() : cabeza(nullptr), cola(nullptr), size(0) {}

// destructor
ListaEstudiantes::~ListaEstudiantes(){
    NodoLista* actual = cabeza;
    while (actual) {
        NodoLista* sig = actual -> siguiente;
        delete actual;
        actual = sig;
    }
}

// funcionalidades 
bool ListaEstudiantes::insertar(const Estudiante& e) {
    // se busca si el carné existe, sino se añade, si es el primero es la cabeza de la fila y el último que se lee de la cola, sino solo se añade al final y se sincroniza con la cola
    if (buscarPorCarne(e.getCarne())) return false; // si hay otro estudiante con el mismo carné no se mete, porque estaría repetido, apendido por medio de internet
    NodoLista* nuevo = new NodoLista(e); // se crea un nuevo nodo
    if(!cabeza){ // si está vacía es el primero, por ende sería la primer cabeza
        cola = nuevo; // se asigna como cabeza y cola porque tienen que estar sincronizadas
        cabeza = nuevo; 
    } else{
        cola->siguiente = nuevo; // se asigna el nodo como siguiente en la cola
        nuevo-> anterior = cola; 
        cola = nuevo; //se actualiza la cola
    }
    ++size; // aumenta el tamaño de la lista
    return true;
}

bool ListaEstudiantes::eliminar(int carne){
    // la manera en la que lo vamos a hacer es acomodando todo el árbol y la cola para que no se rompa nada y luego se elimina cuando el seguro
    NodoLista* n = buscarPorCarne(carne); // se busca el carné
    if (n == nullptr) return false; // si no existe se devuelve falso
    if (n->anterior){ // si el nodo no es la cabeza si tiene uno anterior, se asigna el siguiente del anterior como siguiente de este
        n-> anterior->siguiente = n-> siguiente;
    } else{ // si es la cabeza, se asigna el siguiente como cabeza
        cabeza = n->siguiente;
    }
    if(n->siguiente){ // si el nodo no es el último se asigna el anterior del siguiente como anterior de este
        n->siguiente->anterior = n->anterior;
    } else{ // si es el final se asigna el anterior como el actual
        cola = n->anterior;
    }
    delete n; // se elimina el nodo
    --size; // se disminuye el tamaño
    return true; // hay que retornar algo
}

bool ListaEstudiantes::modificar(int carne, Estudiante nuevo){
    // vamos a buscar el carné y si se encuentra se modifica sin afectar ni el carné si su posición en la lista ni la cola
    NodoLista* n = buscarPorCarne(carne); // busca mos el carné
    if (n == nullptr) return false; // si no existe, no hacemos nada
    n->dato = nuevo; // se asigna el nuevo dato como dado del nodo
    n->dato.setCarne(carne); // el carné nunca cambia
    return true; 
}

NodoLista* ListaEstudiantes::buscarPorCarne(int carne) const{
    // vamos a hacer un for que recorra toda la lista 
    for (NodoLista* a = cabeza; a; a=a->siguiente){ // for empieza en la cabeza, sigue si hay un nodo, y llega al siguente
        if (a->dato.getCarne() == carne) return a; // ternario aprendido de internet para hacer los if más sencillos. este dice que si el carné es encontrado se devuelve el nodo al que pertenece
    }
    return nullptr; // si no lo encuentra se devuelve null
}

NodoLista* ListaEstudiantes::buscarPorNombre(string nombre) const{
    for (NodoLista* a = cabeza; a; a = a->siguiente){ // mismo for que antes
        if (minusculas(a->dato.getNombre()).find(minusculas(nombre)) != string::npos) return a;
    } // ternario para encontrar el nombre, find hace que si se encuentra algo igual dentro del string devuelve la posición, y si no se encuentra devuelve npos, por eso se compara con npos para saber si se encontró o no. de esta manera se puede buscar por partes, como el apellido si se quiere
    return nullptr;
}

NodoLista* ListaEstudiantes::buscarPorCorreo(string nombre) const{
    // la estrategia de este es pasar las letras a minúscula, con un for que recorra toda la lista. comparamos y retornamos el nodo si se encuentra
    for (NodoLista* a = cabeza; a; a = a->siguiente){ // desde la cabeza, mientras exista un nodo, corre al siguente
        if (minusculas(a->dato.getCorreo()).find(minusculas(nombre)) != string::npos) return a;
    } // ternario para obtener el correo. 
    return nullptr;
}

void ListaEstudiantes::mostrarTodos() const{
    if(estaVacia()){
        cout << "Lista vacía, no hay nada que buscar" << endl;
        return;
    }
    int i = 1;
    for (NodoLista* a = cabeza; a; a = a-> siguiente) {
        // cout << i << ". " << a->dato.getCarne() << ", " << a-> dato.getNombre() << ", " << a->dato.getCorreo() << endl;
        cout << i << endl; 
        a->dato.mostrar();// mostramos el indice y se usa el mostrar() que hicimos en estudiante.h
        i++;
    }
    
}

