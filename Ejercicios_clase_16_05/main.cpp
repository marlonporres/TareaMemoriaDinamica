#include <iostream>

using namespace std;

class Nodo {
public:
	int dato;
	Nodo* siguiente;

	Nodo(int valor) {
		dato = valor;
		siguiente = nullptr;
	}


};

int main() {

	Nodo* primero = new Nodo(10);
	Nodo* segundo = new Nodo(20);
	Nodo* tercero = new Nodo(30);

	primero->siguiente = segundo;
	segundo->siguiente = tercero;

	Nodo* actual = primero;

	while (actual != nullptr) {
		cout << actual->dato << "->";
		actual = actual->siguiente;

	}

	cout 

}