
#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
private:
    // Attributes
    int nelem;
    BSNode<T>* root;

    // Recursive search
    BSNode<T>* search(BSNode<T>* n, T e) const{
        if(n == nullptr)
            throw std::runtime_error("Element not found");
        if(n->elem == e){
            return n;
        }
        if(e<n->elem){
            return search(n->left,e);
        }
        else{
            return search(n->right,e);
        }
        
    }

    // Recursive insertion
    BSNode<T>* insert(BSNode<T>* n, T e){
        if(n == nullptr){
            return new BSNode<T>(e,nullptr,nullptr);
        }
        if(e < n->elem){
            n->left=insert(n->left,e);
        }
        else if(e == n->elem){
            throw std::invalid_argument("This element already exists");
        }
        else{
            n->right=insert(n->right,e);
        }
            return n;
    }

    // Inorder traversal
    void print_inorder(std::ostream& out, BSNode<T>* n) const{
        if(n == nullptr){
            return ;
        }
        print_inorder(out,n->left);
        out<<n->elem<<" ";
        print_inorder(out,n->right);
    }

    // Recursive removal
    BSNode<T>* remove(BSNode<T>* n, T e){

        if(n == nullptr){
            throw std::invalid_argument("Cannot acess nulpptr elements");
        }

        if(e < n->elem){
            n->left=remove(n->left,e);
        }

        else if(e > n->elem){
            n->right=remove(n->right,e);
        }

        else{

            if((n->left == nullptr) && (n->right == nullptr)){
                delete n;
                return nullptr;
            }

            else if((n->left != nullptr) && (n->right != nullptr)){
                T new_elem = max(n->left);
                n->elem=new_elem;
                n->left = remove_max(n->left);
            }

            else{
                if(n->left == nullptr){
                    BSNode<T>* aux= n->right;
                    delete n;
                    return aux;
                }
                else{
                   BSNode<T>* aux= n->left;
                    delete n;
                    return aux;
                }
            }


        }
            return n;
    }

    // Auxiliary methods for removal
    T max(BSNode<T>* n) const {
        while(n->right != nullptr) {
        n = n->right;
        }

        return n->elem;
    }

    BSNode<T>* remove_max(BSNode<T>* n){
        if(n->right == nullptr){
            BSNode<T>* aux = n->left;
            delete n;
            return aux;
        }

        n->right = remove_max(n->right);
        return n;
    }

    // Memory management
    void delete_cascade(BSNode<T>* n) {
        if (n == nullptr)
         return;

       delete_cascade(n->left);
       delete_cascade(n->right);

     delete n;
    }   

public:
    // Constructor
    BSTree() : root(nullptr),nelem(0){}

    // Size
    int size() const{
        return nelem;
    }

    // Search
    T search(T e) const{
            return search(root,e)->elem;
    }

    // Access operator
    T operator[](T e) const {
        return search(e);
    }       

    // Insert
    void insert(T e){
        root = insert(root,e);
        nelem++;
    }

    // Print
    friend std::ostream& operator<<(std::ostream& out, const BSTree<T>& bst) {
        bst.print_inorder(out, bst.root);
        return out;
    }

    // Remove
    void remove(T e){
            root=remove(root,e);
            nelem--;
    }

    // Destructor
    ~BSTree(){
        delete_cascade(root);
    }
};

#endif
