#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "../PRA_2627_P1/ListLinked.h"

using namespace std;

template <typename V>
class HashTable: public Dict<V> {
    private:

	int n;							  // número total de elementos almacenados en esas listas
	int max;							  // número de listas enlazadas que hemos creado (EL tamaño de la tabla)
	ListLinked<TableEntry<V>>* table;		  // puntero a una lista que tiene como datos TableEntry (pares clave → valor), pero La tabla Hash va ser un vector de listas y este va a apuntar a la primera lista

int h(string key){
	int suma=0;
	for(int i=0; i<key.size(); i++)
		suma += key[i];

	return suma%max;
}


    public:

 HashTable(int size){									//constructor 
	table = new ListLinked<TableEntry<V>>[size];
	n=0;
	max = size;
 
 }

~HashTable() override{									//destructor 
	delete[] table;
}

int capacity(){		
	return max;
}

int entries() override {
return n;
}


V operator[](string key)	{					//Con el indice llegamos a la lista que contiene las pares que tienen el mismo clave 
int indice = h(key);

	if(table[indice].size() == 0)
		throw runtime_error("no hay elemntos con el clave indicado");

	else{
		for(int i=0; i < table[indice].size(); i++){
			if(table[indice].get(i).key == key)
				return table[indice].get(i).value;  
	}
}

throw runtime_error("clave no encontrado");

}

friend ostream& operator<<(ostream& out, const HashTable<V>& ht){
	out <<"nº de entradas: "<< ht.n<<"\nCapacidad: "<< ht.max <<"\nElementos de cada cubeta: "<<endl;
	for(int i=0; i < ht.max; i++)
		out << "Cubeta " << i <<": "<< ht.table[i] << endl;        // aquí usamos con cada lista el operador sobrecargado [] que se encarga de imprimir los elementos de la lista
	
	return out;
}

void insert(string key, V value) override{
int	indice = h(key);
	TableEntry<V> par(key,value);

	if(table[indice].search(par) == -1)		// Es posible realizar esta comprarción (la comparación que se hace dentro del search)  entre pares porque hemos sobrecargado los operadores == y != en la clase que respresenta pares
		table[indice].append(par);
	else										// adémas el hecho de que se considera que dos pares son iguales si sus claves se coincidan es algo inteligente porque simplifica mucho las búsquedas
		throw runtime_error("hay un par que tiene el mismo clave");

	n++;
}

V search(string key) override{					// devuelve el value del par que tiene el que pasado como argumento
int	indice = h(key);
TableEntry<V> par(key);

	if (table[indice].search(par)==-1)
		throw	runtime_error("El valor del par buscado no existe");

	int pos_en_lista = table[indice].search(par);
		
	return table[indice].get(pos_en_lista).value;
        
};

V remove (string key) override {
int indice = h(key);
TableEntry<V> par(key);

if(table[indice].search(par) == -1)
	throw runtime_error("El par buscado no existe");

int pos_en_lista = table[indice].search(par); 

V valor_par = table[indice].remove(pos_en_lista).value;
n--;
return valor_par;
}






};

#endif
