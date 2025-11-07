#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "exceptions.h"
#include <iostream>

template <typename T>
class Node {
private:
    T data;
    Node<T>* next;

public:
    Node(T data) : data(data), next(nullptr) {}
    
    T getData() const {
        return data;
    }
    
    void setData(T data) {
        this->data = data;
    }
    
    Node<T>* getNext() const {
        return next;
    }
    
    void setNext(Node<T>* next) {
        this->next = next;
    }
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;

public:
    LinkedList() : head(nullptr) {}
    
    ~LinkedList() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* temp = current;
            current = current->getNext();
            delete temp;
        }
    }
    
    void add(T data) {
        Node<T>* newNode = new Node<T>(data);
        
        if (head == nullptr) {
            head = newNode;
        } else {
            Node<T>* current = head;
            while (current->getNext() != nullptr) {
                current = current->getNext();
            }
            current->setNext(newNode);
        }
    }
    
    int getSize() const {
        int count = 0;
        Node<T>* current = head;
        while (current != nullptr) {
            count++;
            current = current->getNext();
        }
        return count;
    }
    
    bool isEmpty() const {
        return head == nullptr;
    }
    
    T getAt(int index) {
        if (isEmpty()) {
            throw EmptyListException();
        }
        
        if (index < 0 || index >= getSize()) {
            throw TallerException("Indice fuera de rango");
        }
        
        Node<T>* current = head;
        for (int i = 0; i < index; i++) {
            current = current->getNext();
        }
        
        return current->getData();
    }
    
    void display() const {
        Node<T>* current = head;
        while (current != nullptr) {
            std::cout << current->getData() << " ";
            current = current->getNext();
        }
        std::cout << std::endl;
    }
};

#endif
