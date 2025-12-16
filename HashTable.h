#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

// MODIFICAR ESTA RUTA SEGÚN VUESTRO PROYECTO
#include "../PRA_2324_P1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {

private:
    int n;      // número de elementos guardados
    int max;    // número de cubetas
    ListLinked<TableEntry<V>> *table; // array dinámico de listas enlazadas

    // Función hash: suma de ASCII % max
    int h(std::string key) {
        int sum = 0;
        for (int i = 0; i < (int)key.size(); i++) {
            sum += int(key.at(i));
        }
        return sum % max;
    }

public:

    // Constructor
    HashTable(int size) {
        max = size;
        n = 0;
        table = new ListLinked<TableEntry<V>>[size];
    }

    // Destructor
    ~HashTable() {
        delete[] table;
    }

    // Número de cubetas
    int capacity() {
        return max;
    }

    // Número de elementos almacenados
    int entries() override {
        return n;
    }

    // INSERTAR
    void insert(std::string key, V value) override {
        int pos = h(key);
        TableEntry<V> tkey(key);

        if (table[pos].search(tkey) != -1) {
            throw std::runtime_error("Key '" + key + "' already exists!");
        }

        table[pos].append(TableEntry<V>(key, value));
        n++;
    }

    // BUSCAR
    V search(std::string key) override {
        int pos = h(key);
        TableEntry<V> tkey(key);

        int index = table[pos].search(tkey);
        if (index == -1) {
            throw std::runtime_error("Key '" + key + "' not found!");
        }

        return table[pos].get(index).value;
    }

    // ELIMINAR
    V remove(std::string key) override {
        int pos = h(key);
        TableEntry<V> tkey(key);

        int index = table[pos].search(tkey);
        if (index == -1) {
            throw std::runtime_error("Key '" + key + "' not found!");
        }

        V val = table[pos].get(index).value;
        table[pos].remove(index);
        n--;

        return val;
    }

    // OPERADOR []
    V operator[](std::string key) {
        return search(key);
    }

    // IMPRIMIR LA TABLA
    friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &ht) {

        out << "HashTable [entries: " << ht.n
            << ", capacity: " << ht.max << "]\n";
        out << "==============\n\n";

        for (int i = 0; i < ht.max; i++) {
            out << "== Cubeta " << i << " ==\n\n";
            out << ht.table[i];
            out << "\n";
        }

        out << "==============\n";

        return out;
    }
};

#endif
