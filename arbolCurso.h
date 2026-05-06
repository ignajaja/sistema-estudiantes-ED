#pragma once
#include <iostream> 
#include <string>
#include <vector>

using namespace std;

// hacemos un enum para todos los diferentes tipo de nodo que pueden estar dentro del árbol
enum class TipoNodo {
    CURSO,
    UNIDAD,
    TEMA,
    SUBTEMA,
    RECURSO,
    ACTIVIDAD
};

static string tipoNodoAString(TipoNodo t);

struct NodoCurso {
    string nombre;
    TipoNodo tipo;
    string descripcion;
    vector<NodoCurso*> hijos;
    NodoCurso* padre;

    NodoCurso(const string& nom, TipoNodo t, const string& desc = "", NodoCurso* p = nullptr) : nombre(nom), tipo(t), descripcion(desc), padre(p){}

    ~NodoCurso() {
        for (NodoCurso* h : hijos) delete h;
    }

    bool esHoja() const { return hijos.empty();}
    
};

class ArbolCurso{
    private:
        NodoCurso* raiz;
    
        NodoCurso* buscarNodo(NodoCurso* nodo, const string& nombre) const;
        void mostrarArbol(NodoCurso* nodo, int nivel) const;
        void mostrarHojas(NodoCurso* nodo) const;
        int altura(NodoCurso* nodo) const;
        int contarDescendientes(NodoCurso* nodo) const;
        int contarNodos(NodoCurso* nodo) const;
        void rutaNodo(NodoCurso* objetivo, vector<string>& ruta) const;

    public:
        ArbolCurso();
        ~ArbolCurso();
        
        bool crearCurso(const string& nombre, const string& desc = "");
        bool agregarHijo(const string& nomPadre, const string& nomHijo, TipoNodo tipo, const string& desc="");
        bool eliminarHoja(const string& nombre);

        NodoCurso* buscar(const string& nombre) const;
        void mostrar() const;
        void mostrarHojas() const;
        int altura() const;
        int cantidadNodos() const;
        int nivelNodo(const string& nombre) const;
        int descendientesNodo(const string& nombre) const;
        void mostrarRuta(const string& nombre) const;
        bool estaVacio() const{return raiz == nullptr;}
        NodoCurso* getRaiz() const {return raiz;}
};


// funciones 
string tipoNodoAString(TipoNodo t){
    switch(t){
        case TipoNodo::CURSO: return"Curso";
        case TipoNodo::UNIDAD: return"Unidad";
        case TipoNodo::TEMA: return"Tema";
        case TipoNodo::SUBTEMA: return"Subtema";
        case TipoNodo::RECURSO: return"Recurso";
        case TipoNodo::ACTIVIDAD: return"Actividad";
        default: return "Desconocido";
    }
}

// constructores
ArbolCurso::ArbolCurso() : raiz(nullptr){}
ArbolCurso::~ArbolCurso(){delete raiz;}

bool ArbolCurso::crearCurso(const string& nombre, const string& desc){
    if (raiz) return false; // si ya es un curso, no se puede meter un curso dentro de otro
    raiz = new NodoCurso(nombre, TipoNodo::CURSO, desc,nullptr); // lo hacemos la raiz
    return true;
}
bool ArbolCurso::agregarHijo(const string& nomPadre, const string& nomHijo, TipoNodo tipo, const string& desc){
    NodoCurso* p = buscar(nomPadre); // buscamos el padre
    if (p == nullptr) return false; // si no hay padre, estonces no podemos agregarle el hijo
    NodoCurso* nuevo = new NodoCurso(nomHijo, tipo, desc, p); // creamos con ayuda del constructor
    p->hijos.push_back(nuevo); // lo metemos con .push_back, esto agrega un nuevo elemento al final de un contenedor, en este caso nuestro árbol de cursos, y le asignamos el nuevo
    return true;
}

bool ArbolCurso::eliminarHoja(const string& nombre) {
    NodoCurso* nodo = buscar(nombre); // buscamos el nodo por nombre
    if(!nodo || !nodo->esHoja()) return false; // si no se encuentra o no es una hoja, no se puede eliminar
    if(!nodo->padre) { // es la raiz y está en totalmente sola
        delete raiz; // elimina la raiz, que es él mismo
        raiz = nullptr;
        return true;
    }

    vector<NodoCurso*>& hermanos = nodo->padre->hijos; // creamos un vector de los hermanos, que son los hijos del padre
    for (auto it = hermanos.begin(); it != hermanos.end(); ++it){ // hacemos un it, esto es estándar aprendido de internet para hacer for
        if( *it == nodo) { // si es un nodo
            hermanos.erase(it); // lo elimina de entre los hermanos
            nodo->hijos.clear(); // se hace un clear de los hijos porque hay situaciones en las que el vector hijos no se limpiaba
            delete nodo; // elimina el nodo en sí
            return true;
        }
    }
    return false; // no se encontró el nodo
}

NodoCurso* ArbolCurso::buscarNodo(NodoCurso* nodo, const string& nombre) const{
    if (nodo == nullptr) return nullptr; // si no lo encuentra sale y dice null
    if (nodo->nombre == nombre) return nodo; // si el actual es el nodo, lo retorna
    for (NodoCurso* h : nodo->hijos){ // recorre todos los hijos
        NodoCurso* res = buscarNodo(h, nombre);
        if (res) return res;
    }
    return nullptr;
}

NodoCurso* ArbolCurso::buscar(const string& nombre) const{
    return buscarNodo(raiz, nombre);
}

void ArbolCurso::mostrarArbol(NodoCurso* nodo, int nivel) const{
    if(nodo == nullptr) return;
    string indent(nivel * 3, ' '); // muestra la identación con espacios, dependiendo el nivel
    cout << indent << tipoNodoAString(nodo->tipo) << ": " << nodo->nombre;
    if (!nodo->descripcion.empty()) cout << ". Descripción: " << nodo->descripcion;
    cout << endl; // si hay una descripción la muestra en pantalla
    for (NodoCurso* h : nodo->hijos) // se llama recursivamente para mostrar todos los nodos de todos los niveles
        mostrarArbol(h, nivel+1);
}

void ArbolCurso::mostrar() const{
    if (raiz == nullptr) {
        cout << "Árbol vacío" << endl;
        return;
    }
    mostrarArbol(raiz, 0);
}

void ArbolCurso::mostrarHojas(NodoCurso* nodo) const{
    if (nodo == nullptr) return;
    if (nodo->esHoja()){ // si es una hoja pasa, todo lo demás no
        cout << tipoNodoAString(nodo->tipo) << " " << nodo->nombre << endl; //muesta el nodo
        return; 
    }
    for (NodoCurso* h : nodo->hijos) mostrarHojas(h);
} 

void ArbolCurso::mostrarHojas() const{mostrarHojas(raiz);}

int ArbolCurso::altura(NodoCurso* nodo) const{
    if (!nodo || nodo->esHoja()) return 0; // si no existe el nodo o es una hoja, retorna
    int maximo = 0;
    for (NodoCurso* h : nodo->hijos) { // saca los hijos de cada nodo 
        int hh = altura(h); // hh va a ser la altura del nodo
        if (hh > maximo) maximo = hh; // si es más grande que el máximo anterior, se vuelve el nuevo máximo
    }
    return 1 + maximo; // retorna el máximo más uno, porque el índice comienza en 0
}

int ArbolCurso::altura() const {return altura(raiz);}

int ArbolCurso::contarNodos(NodoCurso* nodo) const{
    if (nodo == nullptr) return 0; 
    int total = 1; // total va a ser mínimo 1, porque si es cero sale en el return anterior
    for(NodoCurso* h: nodo->hijos) total += contarNodos(h); // saca los hijos y los suma con el resto del árbol
    return total; // retorna el total de nodos
}

int ArbolCurso::cantidadNodos() const {return contarNodos(raiz);}

int ArbolCurso::nivelNodo(const string& nombre) const{
    NodoCurso* nodo = buscar(nombre); // busca el nodo por nombre
    if (nodo == nullptr) return -1; // si no existe, retorna -1 
    int nivel = 0; 
    NodoCurso* actual = nodo->padre; // saca el padre el nodo
    while (actual) {++nivel; actual = actual->padre;} // hace un while y le da el valor actual a el padre, así se va para arriba paso a paso y aumenta el nivel, al final termina cuando llegue a la raiz del árbol, y ahí nivel obtiene el valor de en qué nivel estaba el nodo
    return nivel;
}

int ArbolCurso::contarDescendientes(NodoCurso* nodo) const{
    if (nodo == nullptr) return 0; // si no existe retorna null
    int total = 0; // hacemon un total
    for (NodoCurso* h: nodo->hijos) total += 1 + contarDescendientes(h); // busca en los hijos del nodo, al final retorna la suma de todos los nodos bajo el nodo que metimos, el += 1 les da el valor cada que se llama
    return total;
}

int ArbolCurso::descendientesNodo(const string& nombre) const {
    NodoCurso* nodo = buscar(nombre);
    return nodo ? contarDescendientes(nodo) : -1;
}

void ArbolCurso::mostrarRuta(const string& nombre) const {
    NodoCurso* nodo = buscar(nombre); // lo buscamos por nombre
    if (nodo == nullptr){
        cout << "No se encontró el nodo"<< endl; // si el nombre estaba mal o no existe, lo decimos en terminal
        return;
    }
    vector<string>ruta; // hacemos un vector para añadir su ruta 
    NodoCurso* actual = nodo; // nuestro nodo va a ser el nodo a buscar
    while(actual){
        ruta.insert(ruta.begin(), actual->nombre); // mete en el vector todo nodo por el que pase
        actual = actual->padre; // sube hacia el padre, para seguir la ruta
    }
    for (size_t i = 0; i < ruta.size(); ++i){ // hacemos un for para imprimir todos los datos dentro del vector
        if(i>0) cout << " > ";
        cout << ruta[i];
    }
    cout << endl;
}