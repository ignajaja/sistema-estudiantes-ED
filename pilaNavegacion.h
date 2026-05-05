#pragma once
#include <string>
#include <iostream>
#include <stdexcept>

using namespace std;

struct EntradaNavegacion{
    int carne;
    string nombreNodo;
    string tipoAccion;
    string timestamp;
};

struct NodoPila{
    EntradaNavegacion dato;
    NodoPila* siguiente;
    explicit NodoPila(const EntradaNavegacion& e) :dato(e), siguiente(nullptr){}
};


class PilaNavegacion{
private:
    NodoPila* tope;
    int tam;
public:
    PilaNavegacion();
    ~PilaNavegacion();

    void push(const EntradaNavegacion& e);
    bool pop();
    const EntradaNavegacion& peek() const;

    bool estaVacia() const{return tam == 0;}
    int tamanno() const{return tam;}

    void mostrarHistorial() const;
    void limpiar();

    NodoPila* getTope() const {return tope;}
};

// constructores
PilaNavegacion::PilaNavegacion() :tope(nullptr), tam(0) {}
PilaNavegacion::~PilaNavegacion() {limpiar();}

// push, para agregar un nuevo elemento a la pila
void PilaNavegacion::push(const EntradaNavegacion& e) {
    NodoPila* nuevo = new NodoPila(e);
    nuevo->siguiente = tope;
    tope = nuevo; // en una pila, el último elemento es el primero en salir
    ++tam; // aumentamos el tamano
}

// pop, para eliminar el último elemento de la pila, este es util para hacer la función de deshacer la última acción académica
bool PilaNavegacion::pop(){
    if(estaVacia()) return false; // si la pila está vacía, no podemos eliminar nada
    NodoPila* temp = tope; // agarramos el valor del topa de la pila
    tope = tope->siguiente; // el nuevo tope es el que estaba antes del último en la pila
    delete temp; // borramos la variable que hicimos con el último valor, el que queríamos borrar
    --tam; // reducimos el tamaño de la pila
    return true;
}

const EntradaNavegacion& PilaNavegacion::peek() const{
    if(estaVacia()) throw runtime_error("Pila vacía"); // usamos la librería de <stdexcept> para tirar el error de que la pila está vacía
    return tope->dato;
}

void PilaNavegacion::mostrarHistorial() const{
    // para mostrar el historia, vamos a recorrer toda la pila, desde el actual hasta el primero que metimos, de modo que vamos de atrás hacia adelante
    if(estaVacia()){
        cout << "El historial está vacío" << endl; // si está vacío no hacemos nada
        return;
    }
    int i = 1; // hacemos un contador, para llevar el órden de los elementos de la pila
    for(NodoPila* actual =tope; actual;actual = actual->siguiente){
        cout 
            << " "
            << i++ 
            // bug 3
            << actual->dato.timestamp
            << " " 
            << actual->dato.tipoAccion 
            << " " 
            << actual->dato.nombreNodo 
            << " "
            << " carné: " 
            << actual->dato.carne 
            << endl; 
    }
}

void PilaNavegacion::limpiar(){
    // muy sencillo, mientras la pila no esté vacía, no paramos de hacer pop(), esto va eliminando uno a uno todos los elementos hasta que no quede ninguno, en ese momoento para y nuetra pila queda vacía, o sea limpia
    while (!estaVacia()) pop(); 
    return;
}