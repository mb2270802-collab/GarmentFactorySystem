 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
#ifndef QUEUE_H
#define QUEUE_H

#include "models.h"

struct Queue {
public:
    Queue();                        
    ~Queue();                       

     
    void enqueue(const string& invoiceID);

     
     
    bool dequeue(string& out);

     
     
    bool front(string& out) const;

     
    bool isEmpty() const;

     
    int size() const;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

private:
    struct Node {
        string invoiceID;
        Node*  next;
    };
    Node* head;                     
    Node* tail;                     
    int   count;
};

#endif  
