#include <iostream>

using namespace std;

//Creamos nuestro molde del Nodo con un dato y un puntero apuntando al siguiente nodo
struct Nodo {
    int dato;
    Nodo* siguiente;
};

int main() {
    //Iniciamos declarando 2 punteros llamados inicio y final ambos apuntando hacia NULL para mejor control
    Nodo* inicio = NULL;
    Nodo* final = NULL;
    //Declaramos una variable para poder usarla en el menú interactivo
    char opcion;
    //Usamos una estructura de control "do while" para repetir el proceso hasta que el usuario decida lo contrario  
    do
    {
        //Preguntamos al usuario si desea ingresar un nuevo valor o no.
        cout << "Desea ingresar un nuevo valor? (S/N): ";
        cin >> opcion;
        //Si el usuario decide agregar un valor procedemos a crear la variable para guardar el dato.
        if (opcion == 's' || opcion == 'S') {
            int valor;
            cout << "Ingrese el valor: ";
            cin >> valor;
            //Prestamos un espacio de memoria para el puntero nuevo nodo
            Nodo* nuevoNodo = new Nodo();
            nuevoNodo->dato = valor;
            nuevoNodo->siguiente = NULL;
            //Si aún no han ingresado nada declaramos tanto al inicio como el final al puntero nuevoNodo.
            if (inicio == NULL) {
                inicio = nuevoNodo;
                final = nuevoNodo;
            }
            //De lo contrario si ya hay un valor en nuevoNodo y se lo asignamos a final/siguiente
            else {
                final->siguiente = nuevoNodo;
                final = nuevoNodo;
            }
        }
    //El ciclo se rompe hasta que el usuario ingresa un dato diferente a s/S
    } while (opcion == 's' || opcion == 'S');
    //Si el usuario decide que no quiere seguir agregando datos procedemos a mostrar los datos dentro de los nodos.
    cout << "\nContenido de la lista:\n\n";
    //Usamos un puntero comodín para iterar por el nodo inicio
    Nodo* actual = inicio;
    //Mientras el puntero comodín sea distinto de NULL imprimimos el nodo que contiene los valores ingresados por el usuario.
    while (actual != NULL) {
        cout << "[" << actual->dato << " | ";

        if (actual->siguiente != NULL) {
            cout << "* ] -> ";

        }
        else
        {
            cout << "NULL]";
        }
          
        actual = actual->siguiente;
    }
    cout << endl;

    // --- FASE DE LIBERACIÓN DE MEMORIA ---

    // Regresamos nuestro puntero comodín al inicio de la lista para empezar a borrar
    actual = inicio;

    // Mientras haya nodos en la lista...
    while (actual != NULL) {
        // 1. Guardamos la dirección del nodo actual en un puntero 'temporal' para no perderlo
        Nodo* temporal = actual;

        // 2. Avanzamos nuestro puntero comodín al SIGUIENTE nodo. 
        // Hacemos esto ANTES de borrar, porque si borramos primero, perdemos la ruta.
        actual = temporal->siguiente;

        // 3. Ahora que ya estamos a salvo en el siguiente nodo, destruimos el nodo anterior
        // devolviendo la memoria a la computadora.
        delete temporal;
    }

    return 0;

    