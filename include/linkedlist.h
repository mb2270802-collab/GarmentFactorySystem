

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "models.h"

struct SupplierList {
public:
    SupplierList();              
    ~SupplierList();               
     bool insert(const Supplier& s);

     bool remove(const string& supplierID);

     bool search(const string& supplierID, Supplier& result) const;
    
     void display() const;
     
     int size() const;
    
     bool isEmpty() const;

     SupplierList(const SupplierList&) = delete;    
     SupplierList& operator=(const SupplierList&) = delete;   
    

     private:
         struct Node {
             Supplier data;
             Node* next;
     
         };
     
         Node* head;                    
         Node* tail;                
         int count;
     };
     
     #endif 

   


   
     
