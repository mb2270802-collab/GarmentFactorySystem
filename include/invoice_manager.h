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
    Invoice findInvoice(const std::string& invoiceID) const;
    bool editInvoice(const Invoice& updated);
    bool deleteInvoice(const std::string& invoiceID);
    bool undoLastCorrection();

    Invoice nextPendingInvoice() const;
    bool processPendingInvoice(double amount, PaymentMethod method);
    const PaymentReceipt& getLastReceipt() const;
    const std::string& getLastMessage() const;

    bool addSupplier(const Supplier& s);
    bool removeSupplier(const std::string& supplierID);
    Supplier findSupplier(const std::string& supplierID) const;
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
        bool contains(const std::string& invoiceID) const;
        DeleteMarks(const DeleteMarks&) = delete;
        DeleteMarks& operator=(const DeleteMarks&) = delete;

    private:
        struct Node {
            int depth;
            Invoice snapshot;
            Node* next;
        };
        Node* head;
    };

    InvoiceBST invoices;
    Queue pending;
    Stack undoStack;
    DeleteMarks deleteMarks;
    SupplierList suppliers;
    std::string lastMessage;
    PaymentReceipt lastReceipt;

    bool validate(const Invoice& inv);
    bool isValidInvoiceID(const std::string& id) const;
    double roundMoney(double value) const;
    bool isPaid(const Invoice& inv) const;
    bool isPending(const std::string& invoiceID);
    void removeFromPending(const std::string& invoiceID);
    void syncPending(const Invoice& inv);
    bool undoHistoryUsesSupplier(const std::string& supplierID);
};

#endif
