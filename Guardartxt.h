#pragma once
#include "ABBEstudiantes.h"
#include "arbolCurso.h"
#include "colaSolicitudes.h"
#include "listaEstudiantes.h"
#include "PilaNavegacion.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stack>

// este archivo es para guardar en achivos .txt

// para guardar y cargar todos nuestras estructuras de datos, la lista, árbol, árbol de búsqueda binarioa, pila y cola
class Guardar{
    public:
        static bool guardarEstudiantes(const ListaEstudiantes& lista, const string& archivo = "estudiantes.txt");
        static bool guardarArbol(const ArbolCurso& arbol, const string& archivo = "arbol_curso.txt");
        static bool guardarHistorial(const PilaNavegacion& pila, const string& archivo = "historial.txt");
        static bool guardarSolicitudes(const ColaSolicitudes& cola, const string& archivo = "solicitudes.txt");

        static bool cargarEstudiantes (ListaEstudiantes& lista, abbEstudiantes& abb, const string& archivo = "estudiantes.txt");
        static bool cargarArbol (ArbolCurso& arbol, const string& archivo = "arbol_curso.txt");
        static bool cargarHistorial(PilaNavegacion& pila, const string& archivo = "historial.txt");
        static bool cargarSolicitudes(ColaSolicitudes& cola, const string& archivo = "solicitudes.txt");

        static void guardarTodo(const ListaEstudiantes& lista, const ArbolCurso& arbol, const PilaNavegacion& pila, const ColaSolicitudes& cola);
        static void cargarTodo(ListaEstudiantes& lista, abbEstudiantes& abb, ArbolCurso& arbol, PilaNavegacion& pila, ColaSolicitudes& cola);

};

bool Guardar::guardarEstudiantes(const ListaEstudiantes& lista, const string& archivo){
    // ofstream es lo que vamos a usar para poder abrir el archivo de texto
    ofstream f(archivo);
    if(!f.is_open()) return false; // si no está abierto retorna falso

    for (NodoLista* nodo = lista.getCabeza(); nodo; nodo = nodo->siguiente){ // hacemos un for para recorrer todos los nodos de la lista
        const Estudiante& est = nodo->dato; // est (Estudiante) tiene todos los datos que queremos escribir en el archivo
        f <<est.getCarne() << "-" << est.getNombre() << "-" << est.getCorreo() << endl; // esto es lo que vamos a escribir en el archivo, son los datos del estudiante separados por guiones -
    }
    f.close(); // cerramos el archivo 
    return true; // retornamos true porque la función es "bool"
}

bool Guardar::cargarEstudiantes(ListaEstudiantes& lista, abbEstudiantes& abb, const string& archivo){
    // f de nuevo va a ser nuesta manera de acceder al archivo con los datos que queremos cargar
    ifstream f(archivo);
    if(!f.is_open()) return false; //
    string linea; // string linea, esto va a guardar lo que leamos poco a poco el archivo
    while(getline(f,linea)){ // obtenemos la línea del texto
        if(linea.empty()) continue; // si está vacía continúa a la siguiente
        istringstream ss(linea); // ss va a tener la línea por decirlo así
        string token; // hacemos un token que temporalmente va a guardar los datos
        Estudiante est; // y el estudiante al que le vamos a asignar los datos

        getline(ss, token, '-'); est.setCarne(stoi(token)); // la primera línea es el carné del estudiante
        getline(ss, token, '-'); est.setNombre(token); // la siguiente es el nombre
        getline(ss, token, '-'); est.setCorreo(token); // luego el correo

        // actualizamos la lista y el abb de estudiantes con el nuevo estudiante cargado
        lista.insertar(est); 
        // la razón por la que agregamos en vario archivos la línea "#pragma once" en la primera línea de código es que sin eso esta siguiente línea de insertar en el abb no funciona, ya que se llama varias veces el mismo archivo y genera una doble defición, lo que es un error en c++
        abb.insertar(est);
    }
    f.close(); // cerramos archivo 
    return true; // retornamos verdadero, la operación fue exitosa
}

// este uso de guardar y cargar es el que vamos a usar para todos las estructuras que vamos a guardar en archivos


// error
static void guardarNodo(ofstream& f, NodoCurso* nodo, int nivel){
    if(nodo == nullptr) return; // si el nodo no existe, retorna y no hace nada
    f << nivel << "\t" << static_cast<int>(nodo->tipo) << "\t" << nodo->nombre << "\t" << nodo->descripcion << endl;
    for(NodoCurso* h : nodo->hijos)
        guardarNodo(f, h, nivel+1);
}

bool Guardar::guardarArbol(const ArbolCurso& arbol, const string& archivo) {
    ofstream f(archivo);
    if(!f.is_open()) return false;
    guardarNodo(f,arbol.getRaiz(),0);
    f.close();
    return true;
}

bool Guardar::cargarArbol(ArbolCurso& arbol, const string& archivo) {
    ifstream f(archivo);
    if(!f.is_open()) return false;

    stack<pair<int,string>> padres;
    string linea;
    bool primero = true;

    while (getline(f,linea)){
        if(linea.empty()) continue;
        istringstream ss(linea);
        string token;
        int nivel;
        int tipoInt;
        string nombre;
        string desc;

        getline(ss,token, '\t'); nivel = stoi(token);
        getline(ss,token, '\t'); tipoInt = stoi(token);
        getline(ss,nombre,'\t');
        getline(ss,desc,'\t');
        
        TipoNodo tipo = static_cast<TipoNodo>(tipoInt);

        if(primero){
            arbol.crearCurso(nombre,desc);
            padres.push({0,nombre});
            primero = false;
        } else {
            while(!padres.empty() && padres.top().first >=nivel)
                padres.pop();

            string nombrePadre = padres.empty() ? "" : padres.top().second;
            arbol.agregarHijo(nombrePadre, nombre,tipo,desc);
            padres.push({nivel, nombre});
        }
    }
    f.close();
    return true;
}


bool Guardar::guardarHistorial(const PilaNavegacion& pila, const string& archivo){
    ofstream f(archivo);
    if(!f.is_open()) return false;

    for (NodoPila* nodo = pila.getTope(); nodo; nodo = nodo->siguiente){
        const EntradaNavegacion& ent = nodo->dato;
        f << ent.carne << "\t" << ent.nombreNodo << "\t" << ent.tipoAccion << "\t" << ent.timestamp << endl;
    }
    f.close();
    return true;
}

bool Guardar::cargarHistorial(PilaNavegacion& pila, const string& archivo){
    ifstream f(archivo);
    if(!f.is_open()) return false;

    vector<EntradaNavegacion> entradas;
    string linea;
    while (getline(f,linea)) {
        if(linea.empty()) continue;
        istringstream ss(linea);
        string token;
        EntradaNavegacion ent;
        getline(ss, token, '\t'); ent.carne = stoi(token);
        getline (ss, ent.nombreNodo, '\t');
        getline(ss, ent.tipoAccion, '\t');
        getline(ss, ent.timestamp);
    entradas.push_back(ent);
    }
    f.close();
    for (int i = (int)entradas.size() -1; i>=0; --i)
        pila.push(entradas[i]);
    return true;
}


bool Guardar::guardarSolicitudes(const ColaSolicitudes& cola, const string& archivo) {
    ofstream f(archivo);
    if (!f.is_open()) return false;
    cola.exportarArchivo(f);
    f.close();
    return true;
}

bool Guardar::cargarSolicitudes(ColaSolicitudes& cola, const string& archivo){
    ifstream f(archivo);
    if(!f.is_open()) return false;

    string linea;
    while (getline(f,linea)) {
        if (linea.empty()) continue;
        istringstream ss(linea);
        string token;
        int id;
        int carne;
        int tipoInt;
        string descripcion;
        string timestamp;

        getline(ss, token, '\t'); id = stoi(token);
        getline(ss, token, '\t'); carne = stoi(token);
        getline(ss, token, '\t'); tipoInt = stoi(token);
        getline(ss, descripcion, '\t');
        getline(ss, timestamp);

        cola.encolarDesdeArchivo(id, carne, static_cast<TipoSolicitud>(tipoInt), descripcion, timestamp);
    }
    f.close();
    return true;
}

// para guardar todos las ED
void Guardar::guardarTodo(const ListaEstudiantes& lista, const ArbolCurso& arbol, const PilaNavegacion& pila, const ColaSolicitudes& cola){
    try{  // hacemos un try, por si algún archivo no se guarda con éxito lo avise en línea de comandos
        // guardamos todo
        guardarEstudiantes(lista);
        guardarArbol(arbol);
        guardarHistorial(pila);
        guardarSolicitudes(cola);
    } catch (exception& e) {
        cout << "Error cargando un archivo" << endl; // mensaje de que no se pudo
    }

}

void Guardar::cargarTodo(ListaEstudiantes& lista, abbEstudiantes& abb, ArbolCurso& arbol, PilaNavegacion& pila, ColaSolicitudes& cola){
    try{ // otro try por si no se pueden cargar los archivos
        cargarEstudiantes(lista, abb);
        cargarArbol(arbol);
        cargarHistorial(pila);
        cargarSolicitudes(cola);
    } catch (exception& e){
        cout << "Erro al cargar archivos" << endl; // mensaje de que no se pudo cargar
    }
}
