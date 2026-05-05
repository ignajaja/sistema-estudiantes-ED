#pragma once
#include <string>
#include <iostream>

using namespace std;

// hacemos los diferentes tipo de solicitud con diferentes tipos de prioridad
enum class TipoSolicitud{
    REPORTE_ERROR = 1,
    HABILITACION = 2,
    REVISION_TAREA = 3, 
    CONSULTA_ACADEMICA = 4
};

string TipoSolicitudAString(TipoSolicitud tipo);
int prioridadSolicitud(TipoSolicitud tipo);

// hacemos la estructura de la solicitud
struct Solicitud {
    int id;
    int carneEst;
    TipoSolicitud tipo;
    string descripcion;
    string timestamp;
    Solicitud() : id(0), carneEst(0), tipo(TipoSolicitud::CONSULTA_ACADEMICA), descripcion("") {}
    Solicitud(int idE, int carneE, TipoSolicitud tipoE, const string& descripcionE, const string& timestampE) : id(idE), carneEst(carneE), tipo(tipoE), descripcion(descripcionE), timestamp(timestampE) {}
    
    void mostrar() const;
};

struct NodoCola {
    Solicitud dato;
    NodoCola* siguiente;
    explicit NodoCola(const Solicitud& solic) : dato(solic), siguiente(nullptr) {}
};

class ColaSolicitudes
{
private:
    // tenemos una subcola en la que podemos conseguir el primer, último, tamaño, podemos encolar y desencolar etc... para tener una alta con la mayor prioridad y un normal para todo el resto
    struct SubCola
    {
        NodoCola* primero;
        NodoCola* ultimo;
        int tam;

        SubCola() : primero(nullptr), ultimo(nullptr), tam(0) {}
        void encolar(const Solicitud& solic);
        bool desencolar();
        bool estaVacia() const {return tam == 0;}
        void mostrar() const;
        ~SubCola();
    };

    SubCola colaAlta;
    SubCola colaNormal;
    int siguienteId;
    
public:
    //constructores
    ColaSolicitudes();
    ~ColaSolicitudes() = default;

    // encolar va a ser nuestra manera de insertar un dato
    void encolar (int carne, TipoSolicitud tipo, const string& descripcion, const string& timestamp);
    bool atenderSiguiente();
    void mostrarFrente() const;
    void mostrarTodas() const;
    int cantidadPendientes () const;
    bool estaVacia() const;

    void exportarArchivo(ostream & f) const;
    void encolarDesdeArchivo(int id, int carne, TipoSolicitud tipo, const string& descripcion, const string& timestamp);
};

string TipoSolicitudAString(TipoSolicitud tipo) {
    switch(tipo){
        // para mostrar que tipo de solicitud es
        case TipoSolicitud::REPORTE_ERROR: return "Reporte error.";
        case TipoSolicitud::HABILITACION: return "Habilitación.";
        case TipoSolicitud::REVISION_TAREA: return "Revisión tarea.";
        case TipoSolicitud::CONSULTA_ACADEMICA: return "Consulta académica.";
        default: return "Solicitud no reconocida.";
    }
}

int prioridadSolicitud(TipoSolicitud tipo) {
    return static_cast<int>(tipo);
}

// mostramos la solicitud completa con la info del estudiante
void Solicitud::mostrar() const{
    cout << id << " " << carneEst << " " << TipoSolicitudAString(tipo) << " " << timestamp << " " << descripcion << endl;
}

void ColaSolicitudes::SubCola::encolar(const Solicitud& solic) {
    // esta función es para meter una solicitud a la cola
    NodoCola* nuevo = new NodoCola(solic);
    if(ultimo == nullptr){ // si el último no existe es que la cola está vacíá, entonces tanto el primer como el último serán en nuevo que estamos metiendo
        ultimo = nuevo;
        primero = nuevo;
    } else { // sino, hacemos que el siguiente de el último, que sería nulo, sea el nuevo 
        ultimo->siguiente = nuevo;
        ultimo = nuevo;
    }
    ++tam; // aumentamos el tamaño en todo caso
}

bool ColaSolicitudes::SubCola::desencolar(){
    // esta función es para sacar el primero de la cola. como es una cola, el primero que entra es el primero que sale, tenemos que mover todos los nodos uno hacia adelante cuando hacemos esto
    if(primero==nullptr) return false; // si no hay un primero, es que la cola está vacía
    NodoCola* temp = primero; // hacemon un dato temporal para guardar el primer dato
    primero = primero->siguiente; // el primero va a ser el siguiente en la cola
    if(primero == nullptr) ultimo = nullptr; // cuando llega al final de la cola
    delete temp; // borra el dato temporal
    --tam; // reducimos el tamaño
    return true;
}

void ColaSolicitudes::SubCola::mostrar() const{
    for(NodoCola* a = primero; a; a= a->siguiente) // hacemos un for para recorrer toda la cola
        a->dato.mostrar(); // mostramos el dato

}

ColaSolicitudes::SubCola::~SubCola(){
    while(!estaVacia()) desencolar(); // desencolamos dato a dato para vaciar la cola
}

ColaSolicitudes::ColaSolicitudes() : siguienteId(1) {} 

void ColaSolicitudes::encolar(int carne, TipoSolicitud tipo, const string& descripcion, const string& timestamp){
    Solicitud solic(siguienteId++, carne, tipo, descripcion, timestamp); // incializamos la solicitud
    if(prioridadSolicitud(tipo) <= 2) // si la prioridad es de 2 o más, se inseta en la cola alta
        colaAlta.encolar(solic);
    else // sino en la cola normal
        colaNormal.encolar(solic);
}

bool ColaSolicitudes::atenderSiguiente() {
    if(!colaAlta.estaVacia()){ // si no está vacía
        cout << "Atendiendo (Alta prioridad): " << endl; // primero la alta
        colaAlta.primero->dato.mostrar(); // muestra el primero y la quita de la cola
        return colaAlta.desencolar();
    }
    if(!colaNormal.estaVacia()){
        cout << "Atendiendo: " << endl;
        colaNormal.primero->dato.mostrar(); // hace lo mismo que la anterior
        return colaNormal.desencolar();
    }
    cout << "No hay solicitudes pendientes" << endl;
    return false;
}

void ColaSolicitudes::mostrarFrente() const{
    if(!colaAlta.estaVacia()) { // si la alta no está vacía
        cout << "Alta prioridad" << endl; 
        colaAlta.primero->dato.mostrar(); // muestra el primer dato de prioridad alta
    } else if(!colaNormal.estaVacia()) { 
        colaNormal.primero->dato.mostrar(); // muestra el resto de datos
    } else {
        cout << "Cola vacía" << endl;
    }
}

void ColaSolicitudes::mostrarTodas() const{
    if(estaVacia()){
        cout<< "No hay solicitudes" << endl; // si esta vacía no hay solicitudes
        return;
    }
    if(colaAlta.estaVacia() == false){
        cout << "Alta prioridad" << endl; 
        colaAlta.mostrar(); // muesta los datos de prioridad
    } 
    if (colaNormal.estaVacia() == false){
        colaNormal.mostrar(); // muestra el resto
    } else{
        cout<< "Cola vacía" << endl;
    }

}

int ColaSolicitudes::cantidadPendientes() const{
    return colaAlta.tam + colaNormal.tam; // la suma de las colas, tanto la normal como la alta, hacen la cantidad de pendientes
}

bool ColaSolicitudes::estaVacia() const{ 
    return colaAlta.estaVacia() && colaNormal.estaVacia(); // está vacía si la normal y la alta están vacías
}

void ColaSolicitudes::exportarArchivo(ostream& f) const{
    // la manera en la que vamos a pasar la cola al archivo es con "ostream", y el escribir hace que se mande al archivo y se escriba, lo guarda en f, y eso después los escribimos en "escribir(colaAlta)"
    auto escribir = [&] (const SubCola& sc){ 
        for (NodoCola* nodo = sc.primero; nodo; nodo = nodo->siguiente){
            const Solicitud& solic = nodo->dato; // inicializamos la solicitud con el dato del nodo que tenemos
            f <<solic.id << " " << solic.carneEst << " " << static_cast<int>(solic.tipo) << " " << solic.descripcion << " " << solic.timestamp << endl; // se escribe todo en f
        }
    };
    escribir(colaAlta); // escribimos ambas colas
    escribir(colaNormal);
}

void ColaSolicitudes::encolarDesdeArchivo(int id, int carne, TipoSolicitud tipo, const string& descripcion, const string& timestamp){
    Solicitud solic(id, carne,tipo, descripcion, timestamp); // creamos una solicitud
    if(id>=siguienteId) siguienteId = id + 1; // si el id actual es mayor al siguiente, hacemos que el siguiente sea el id más 1, para hacerlo uno nuevo
    if(prioridadSolicitud(tipo) <=2) // acomoda dependiendo si es de alta prioridad o normal
        colaAlta.encolar(solic);
    else
        colaNormal.encolar(solic);
}

