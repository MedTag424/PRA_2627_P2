#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "/home/amine/UPV/PRA/Lab/PRA_2627_P1/ListLinked.h"  // ¡ADAPTA A TU RUTA!

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;
        int h(std::string key);

    public:
        HashTable(int size);
        ~HashTable();
        int capacity();
        V operator[](std::string key);
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th){
            return out;
        }
        
};

#endif
