 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
#ifndef INVOICE_MANAGER_H
#define INVOICE_MANAGER_H

#include "models.h"
#include "stack.h"
#include "queue.h"
#include "linkedlist.h"
#include "bst.h"

class InvoiceManager {
public:
    InvoiceManager();

     

     
     
     
     
     
     
     
     
     
    bool addInvoice(const Invoice& inv);

     
     
    Invoice findInvoice(const string& invoiceID) const;

     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
    bool editInvoice(const Invoice& updated);

     
     
     
     
     
     
    bool deleteInvoice(const string& invoiceID);

     

     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
    bool undoLastCorrection();

     

     
     
     
    Invoice nextPendingInvoice() const;

     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
    bool processPendingInvoice(double amount, PaymentMethod method);

     
     
    const PaymentReceipt& getLastReceipt() const;

     
    const string& getLastMessage() const;

     

    bool addSupplier(const Supplier& s);           

     
     
     
     
     
     
    bool removeSupplier(const string& supplierID);

    Supplier findSupplier(const string& supplierID) const;  
    void displaySuppliers() const;

     

     
     
     
    void showPendingInvoices();

     
     
     
     
     
     
     
     
     
     
     
     
     
     
     
    void showReports() const;

     
     
    void showAllInvoices() const;

     
     
    void showInvoicesPreorder() const;
    void showInvoicesPostorder() const;

     
     
     
     
     
     
    void showAlgorithmReport() const;

private:
     
     
     
     
     
     
     
     
     
     
     
     
    struct DeleteMarks {
    public:
        DeleteMarks();
        ~DeleteMarks();                                    
        void push(int depth, const Invoice& snapshot);
        bool top(int& depth, Invoice& snapshot) const;     
        bool pop();                                        
        void discardDeeperThan(int stackSize);             
        DeleteMarks(const DeleteMarks&) = delete;
        DeleteMarks& operator=(const DeleteMarks&) = delete;
    private:
        struct Node {
            int     depth;
            Invoice snapshot;
            Node*   next;
        };
        Node* head;                                        
    };

    InvoiceBST     invoices;
    Queue          pending;
    Stack          undoStack;
    DeleteMarks    deleteMarks;      
    SupplierList   suppliers;
    string         lastMessage;
    PaymentReceipt lastReceipt;

    bool   validate(const Invoice& inv);               
    bool   isValidInvoiceID(const string& id) const;   
    double roundMoney(double value) const;             
    bool   isPaid(const Invoice& inv) const;           
    bool   isPending(const string& invoiceID);         
    void   removeFromPending(const string& invoiceID); 
     
     
     
     
     
    void   moveToFront(const string& invoiceID);
     
     
     
     
     
     
     
    void   syncPending(const Invoice& inv);
    bool   undoHistoryUsesSupplier(const string& supplierID);  
};

#endif  
