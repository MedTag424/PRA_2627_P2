#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "/home/amine/WSL/UPV/PRA/Lab/PRA_2627_P1/ListLinked.h"  // ¡ADAPTA A TU RUTA!

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>** table;

        int h(std::string key){
            int suma=0;
            for(char letter : key){
                suma+=static_cast<int>(letter);
            }
            return suma%max;
        }

    public:

        HashTable(int size):n(0),max(size) 
        { 
            if(size<1){
                throw std::invalid_argument("Tamano debe ser mayor que 0");
            }
            table=new ListLinked<TableEntry<V>>*[size];
            for (int i = 0; i < size; i++) {
                table[i] = new ListLinked<TableEntry<V>>();
                }
        };
        ~HashTable(){
            for(int i = 0; i<max ;i++){
                delete table[i];
            }
            delete []table;
        };


        //Virtual functions from the DICT
        void insert(std::string key, V value) override{
          int index=h(key);
          TableEntry<V> entry(key,value);
          if(table[index]->search(entry) != -1){
            throw std::runtime_error("Ya existe este Key");
          }
          table[index]->prepend(entry);
          n++;          
        }

        V search(std::string key)override{
            int index=h(key);
            TableEntry<V> entry(key);
            int pos=table[index]->search(entry);
            if(pos != -1){
                return table[index]->get(pos).value;
            }
            throw std::runtime_error("No existe");

        }
        V remove(std::string key) override{
            int index=h(key);
            TableEntry<V> entry(key);
            int pos=table[index]->search(entry);
            V val;
            if(pos != -1){
                val=table[index]->get(pos).value;
                table[index]->remove(pos);
                n--;
                return val;
            }
            throw std::runtime_error("No existe");
            
        }
        
        int entries()const override{
            return n;
        }
        int capacity()const{
            return max;
        }
        V operator[](std::string key){
        return search(key);
        }
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th){
    out << "HashTable [entries: " << th.entries()
        << ", capacity: " << th.capacity() << "]" << std::endl;

    out << "==============" << std::endl;

    for(int i = 0; i < th.max; i++){
        out << std::endl;
        out << "== Cubeta " << i << " ==" << std::endl;
        out << std::endl;

        out << "List => " << *th.table[i] << std::endl;
    }

    out << "==============";

    return out;
}
        
};

#endif
