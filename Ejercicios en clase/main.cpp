#include <iostream>
#include <string>
#include <conio.h>
#include <cstdlib>
#include <windows.h>


using namespace std;

struct Nodo {
    string autor;
    string nombre;
    int duracion; 

    Nodo* siguiente;
    Nodo* anterior;
};

class Reproductor {
private:
    Nodo* head;
    Nodo* tail;
    Nodo* actual;

public:
    Reproductor() {
        head = nullptr;
        tail = nullptr;
        actual = nullptr;
    }

    ~Reproductor() {
        if (head != nullptr) {
            tail->siguiente = nullptr; 

            Nodo* temp = head;
            while (temp != nullptr) {
                Nodo* siguienteNodo = temp->siguiente;
                delete temp;           
                temp = siguienteNodo;
            }
        }
    }

    void agregarCancion(string aut, string nom, int dur) {
        Nodo* nuevo = new Nodo();
        nuevo->autor = aut;
        nuevo->nombre = nom;
        nuevo->duracion = dur;


        if (head == nullptr) {
            head = nuevo;
            tail = nuevo;
            nuevo->siguiente = head;
            nuevo->anterior = head;
        }
        else {
            nuevo->siguiente = head;
            nuevo->anterior = tail;
            tail->siguiente = nuevo;
            head->anterior = nuevo;
            tail = nuevo;
        }
        cout << "Canción agregada: " << nom << endl;
    }

    void reproducirPlaylist() {

        if (head == nullptr) {
            cout << "La playlist está vacía. Agrega canciones primero. \n";
            return;
        }

        actual = head;
        char tecla;

        do {
            system("cls");

            cout << "====================================\n";
            cout << "   📻 REPRODUCIENDO PLAYLIST 📻     \n";
            cout << "====================================\n";
            cout << "🎵 Canción: " << actual->nombre << endl;
            cout << "🎤 Artista: " << actual->autor << endl;
            cout << "⏱️ Duración: " << actual->duracion << " segundos" << endl;
            cout << "====================================\n";
            cout << " [->] Siguiente  |  [<-] Anterior  |  [ESC] Menú\n";

            tecla = _getch();

            if (tecla == 0 || tecla == -32) {
                tecla = _getch();

                if (tecla == 77) {
                    actual = actual->siguiente;
                }
                else if (tecla == 75) {
                    actual = actual->anterior;
                }

            }
        } while (tecla != 27);
    } 

    void mostrarListaCompleta() {
        if (head == nullptr) {
            cout << "La playlist está vacía. \n";
            return;
        }

        Nodo* aux = head;
        int numero = 1;

        cout << "\n====================================\n";
        cout << "        📜 PLAYLIST COMPLETA        \n";
        cout << "====================================\n";

        do {
            cout << numero << ". " << aux->nombre << " - " << aux->autor << "  (" << aux->duracion << " seg)\n";

            aux = aux->siguiente;
            numero++;

        } while (aux != head);

        cout << "====================================\n";
    }
};

int main() {

    SetConsoleOutputCP(65001);

    Reproductor miSpotify;

    int opcion;
    string nombreCancion, nombreAutor;
    int duracionCancion;

    do {
        cout << "\n====================================\n";
        cout << "         🎧 REPRODUCTOR MP3         \n";
        cout << "====================================\n";
        cout << "1. Agregar cancion\n";
        cout << "2. Mostrar lista completa\n";
        cout << "3. Reproducir playlist\n";
        cout << "4. Salir\n";
        cout << "Elige una opcion: ";
        cin >> opcion;

        switch (opcion) {
        case 1:
            cout << "\n--- Nueva Cancion ---\n";
            cout << "Nombre de la cancion: ";
            cin.ignore();
            getline(cin, nombreCancion);

            cout << "Nombre del artista: ";
            getline(cin, nombreAutor);

            cout << "Duracion (en segundos): ";
            cin >> duracionCancion;

            miSpotify.agregarCancion(nombreAutor, nombreCancion, duracionCancion);
            break;

        case 2:
            miSpotify.mostrarListaCompleta();
            break;

        case 3:
            miSpotify.reproducirPlaylist();
            break;

        case 4:
            cout << "\nApagando el reproductor... ¡Hasta pronto! 👋\n";
            break;

        default:
            cout << "❌ Opcion no valida. Intenta de nuevo.\n";
            break;
        }
    } while (opcion != 4);
    
    return 0;
} 

   
