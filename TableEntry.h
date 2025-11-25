#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
public:

	// atributos
	 std::string key;
	V value;

	// constructores
	TableEntry(std::string key, V value) : key(key), value(value) {}

	// solo clave
	TableEntry(std::string key) : key(key), value() {}

	// cadena  vacía
	TableEntry() : key(""), value() {}

	// si comparten clave -> 2 instantes son =
	friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
	return te1.key == te2.key;
    }
	// contrario
	friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
	return te1.key != te2.key;
    }

	// para imprimir
	friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
        out << "('" << te.key << "' => " << te.value << ")";
	return out;
    }
};

#endif

