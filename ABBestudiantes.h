#pragma once
#include "estudiante.h"
 
using namespace std;

struct Nodoabb{
    Estudiante dato;
    Nodoabb* izq;
    Nodoabb* der;

    explicit Nodoabb(const Estudiante& e) : dato(e), izq(nullptr), der(nullptr){}
};


class abbEstudiantes{
    private:
        Nodoabb* raiz;

        Nodoabb* insertar(Nodoabb* nodo, const Estudiante& e);
        Nodoabb* eliminar(Nodoabb* nodo, int carne);
        Nodoabb* minimo(Nodoabb* nodo) const;
        Nodoabb* maximo(Nodoabb* nodo) const;
        void inorden(Nodoabb* nodo) const;
        void preorden(Nodoabb* nodo) const;
        void postorden(Nodoabb* nodo) const;
        int altura(Nodoabb* nodo) const;
        int contarNodos(Nodoabb* nodo) const;
        void destruir(Nodoabb* nodo);

    public:
        abbEstudiantes();
        ~abbEstudiantes();

        void insertar(const Estudiante& e);
        void eliminar(int carne);
        Nodoabb* buscar(int carne) const;
        void recorridoInorden() const;
        void recorridoPreorden() const;
        void recorridoPostorden() const;
        void mostrarMinimo() const;
        void mostrarMaximo() const;
        int mostrarAltura() const;
        int mostrarCantidad() const;
        bool estaVacio() const {return raiz == nullptr;}
        
};

// constructor
abbEstudiantes::abbEstudiantes() : raiz(nullptr) {}
abbEstudiantes::~abbEstudiantes() {destruir(raiz);}

// funciones
void abbEstudiantes::destruir(Nodoabb* nodo){
    if(nodo == nullptr) return;
    destruir(nodo->izq);
    destruir(nodo->der);
    delete nodo;
}

Nodoabb* abbEstudiantes::insertar(Nodoabb* nodo, const Estudiante& e){
    // la manera en la que vamos a ingresar con un nodo y el estudiante, si no existe se crea y se asigna. si es menor que la izquierda se va a la izquierda, si es mayor se va a la derecha, si es igual no se hace nada porque no pueden haber dos carné iguales.
    if (nodo == nullptr) return new Nodoabb(e); // caso que no exista el arbol
    if (e.getCarne() < nodo->dato.getCarne()){ // caso que sea menor que la izquierda
        nodo ->izq = insertar(nodo->izq, e); // se asigna a izquierda
    } else if ((e.getCarne() > nodo->dato.getCarne())) { // caso que sea mayor que la derecha, esta condición junto con la anterior hace que si es igual no se hace nada
        nodo->der = insertar(nodo->der, e); // se asigna a la derecha
    }
    return nodo; // retorno para que se vaya asignando en el árbol
}

// función para insertar
void abbEstudiantes::insertar(const Estudiante& e){
    raiz = insertar(raiz, e);
}

Nodoabb* abbEstudiantes::minimo(Nodoabb* nodo) const{
    // la manera en la que vaoms a buscar el mínimo es ir hacia la izquierda de cada nodo, como está ordenado como un árbol de búsqueda binaria, el de más a la izquieda siempre es el más pequeño
    while (nodo && nodo->izq) nodo = nodo -> izq;
    return nodo;
}

Nodoabb* abbEstudiantes::maximo(Nodoabb* nodo) const{
    // lo mismo que el anterior pero hacia la derecha, que en todo caso es el mayor siempre
    while (nodo && nodo->der) nodo = nodo -> der;
    return nodo;
}

Nodoabb* abbEstudiantes::eliminar(Nodoabb* nodo, int carne) {
    // buscamos el nodo a eliminar, si no se encuentra hace return del nodo actual, si se encuentra se analiza el caso y elimina dependiendo de cada caso
    if (nodo == nullptr) return nodo;
    if (carne < nodo->dato.getCarne()){
        nodo->izq = eliminar(nodo->izq, carne);
    } else if (carne > nodo->dato.getCarne()){
        nodo->der = eliminar(nodo->der, carne);
    }else {
        if ((nodo->izq == nullptr) && (nodo->der == nullptr)){ // caso no tiene hijos
            delete nodo; // se elimina la hoja
            return nullptr; // retorna null para que el padre deje de apuntar a este nodo
        } else if (nodo->izq == nullptr){ // caso tiene un hijo derecho
            Nodoabb* temp = nodo->der; // se guarda el hijo derecho para asignarlo al padre, para que se convierta en el nuevo nodo en esta posición
            delete nodo; // elimina el nodo
            return temp; // retorna el hijo derecho para que el padre del actual apunte a este para no romper la continuidad del árbol
        }else if (nodo->der == nullptr){ // caso tiene un hijo izquierdo
            Nodoabb* temp = nodo->izq; // mismo que el pasado, se guarda pero esta vez el izquierdo
            delete nodo; // se elimina el nodo
            return temp; // que el padre apunte al hijo izquierdo del actual 
        } else{ // caso tiene tanto hijo izquierdo como derecho
            Nodoabb* sucesor = minimo(nodo->der); // se busca el sucesor, que va a ser el nodo más pequeño del árbol derecho, para que ocupe la posición del nodo a eliminar, se hace con el derecho pero también puede ser el más grande de la izquierda
            nodo->dato = sucesor->dato; // asignamos el valor del sucesor al actual, y eliminamos el sucesor de donde estaba
            nodo->der = eliminar(nodo->der, sucesor->dato.getCarne()); // se elimina el nodo
        }
    }
    return nodo; 
}

// con esta función eliminamos el nodo
void abbEstudiantes::eliminar(int carne) { 
    raiz = eliminar(raiz, carne);
}

Nodoabb* abbEstudiantes::buscar(int carne) const{
    // comparamos un actual con nuetro carné, si es mayor que el actual si va a buscar a la derecha, si es menor que el actual a la izquierda y con eso se va a encontrar siempre que exista
    Nodoabb* actual = raiz;
    while (actual){
        if (carne == actual->dato.getCarne()) return actual; // esto es parecido a un caso base, hace que si se encuentra el nodo que buscamos lo retorna
        else if (carne < actual->dato.getCarne()) actual = actual->izq; // si es más pequeño que el actual que estamos viendo, nos vamos a la izquierda
        else actual = actual->der; // si es mayor al actual, se va a buscar a la derecha
    }
    return nullptr; // si no se encuentra es que no existe, retorna null
}

// la manera en la que vamos a hacer esto es si encontramos que el nodo el null, entonces hacemos el return y terminamos ahí, y lo único que cambiamos entre las 3 maneras de órden es cambiar qué se imprime primero, siempre el izq antes del der, pero la raiz es diferente en cada uno
void abbEstudiantes::inorden(Nodoabb* nodo) const {
    if (nodo == nullptr) return;
    inorden (nodo->izq); // izq primero
    nodo->dato.mostrar(); // raiz
    cout << "\n" << endl;
    inorden (nodo->der); // der último
}

void abbEstudiantes::preorden(Nodoabb* nodo) const {
    if (nodo == nullptr) return;
    nodo->dato.mostrar(); // raiz primero
    cout << "\n" << endl;
    preorden (nodo->izq); // izq
    preorden (nodo->der); // der último
}

void abbEstudiantes::postorden(Nodoabb* nodo) const {
    if (nodo == nullptr) return;
    postorden (nodo->izq); // izq primero
    postorden (nodo->der); // der
    nodo->dato.mostrar(); // raiz último
    cout << "\n" << endl;
}

// las funciones para hacer los recorridos
void abbEstudiantes::recorridoInorden() const {inorden(raiz);}
void abbEstudiantes::recorridoPreorden() const {preorden(raiz);}
void abbEstudiantes::recorridoPostorden() const {postorden(raiz);}

void abbEstudiantes::mostrarMinimo() const{
    // llamamos la función minimo() que hicimos antes para recorrer el árbol y mostar el menor
    Nodoabb* min = minimo(raiz);
    if (min) min->dato.mostrar();
    else cout << "el árbol no tiene datos";
}

void abbEstudiantes::mostrarMaximo() const{
    // igual que el anterior, pero esta vez con el mayor, con la función máximo()
    Nodoabb* max = maximo(raiz);
    if (max) max->dato.mostrar();
    else cout << "el árbol no tiene datos";
}

int abbEstudiantes::altura(Nodoabb* nodo) const {
    // se busca el nodo y se cuenta la altura del árbol derecho e izquierdo, se retorna el mayor número más 1, ya que el index inicia en 0 pero la altura debe ser mínimo 1
    if (nodo == nullptr) return 0;
    int alturaIzq = altura(nodo->izq);
    int alturaDer = altura(nodo->der);
    return 1 + (alturaIzq > alturaDer ? alturaIzq : alturaDer);

}
int abbEstudiantes::contarNodos(Nodoabb* nodo) const{
    // recorre el árbol recursivamente y cuenta todos los nodos que hayan, entonces solamente se le debe sumar 1 y tendríamos la suma completa de los nodos del árbol
    if (nodo == nullptr) return 0;
    return 1 + contarNodos(nodo->izq) + contarNodos(nodo->der);
}

int abbEstudiantes::mostrarAltura() const {return altura(raiz);}
int abbEstudiantes::mostrarCantidad() const{ return contarNodos(raiz);}