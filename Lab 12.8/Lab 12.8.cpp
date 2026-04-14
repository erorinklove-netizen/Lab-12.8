// Lab 12.8.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Access rights enum
enum Access { READ, WRITE, FORBIDDEN };

// Doubly linked list element structure
struct Element {
    string name;
    double size;
    string date;
    Access access;
    Element* next;
    Element* prev;
};

// Helper structure to manage the list
struct List {
    Element* head = nullptr;
    Element* tail = nullptr;
};

// 1. Function to add an element to the end of the list
void addElement(List& list, string name, double size, string date, Access access) {
    Element* newElem = new Element{ name, size, date, access, nullptr, list.tail };
    if (list.tail) {
        list.tail->next = newElem;
    }
    else {
        list.head = newElem;
    }
    list.tail = newElem;
}

// 2. Function to print the list
void printList(const List& list, const string& title) {
    cout << "\n=== " << title << " ===\n";
    cout << left << setw(20) << "File Name"
        << setw(10) << "Size"
        << setw(15) << "Date"
        << "Access" << endl;
    cout << string(55, '-') << endl;

    Element* current = list.head;
    if (!current) {
        cout << "The list is empty." << endl;
        return;
    }

    while (current) {
        string accessStr;
        switch (current->access) {
        case READ: accessStr = "Read"; break;
        case WRITE: accessStr = "Write"; break;
        case FORBIDDEN: accessStr = "Forbidden"; break;
        }

        cout << left << setw(20) << current->name
            << setw(10) << current->size
            << setw(15) << current->date
            << accessStr << endl;
        current = current->next;
    }
}

// 3. Function to filter files and return their count
// Creates a new list containing only "Forbidden" access files
int filterAndCountForbidden(const List& source, List& target) {
    int count = 0;
    Element* current = source.head;
    while (current) {
        if (current->access == FORBIDDEN) {
            addElement(target, current->name, current->size, current->date, current->access);
            count++;
        }
        current = current->next;
    }
    return count;
}

// 4. Memory cleanup function
void clearMemory(List& list) {
    Element* current = list.head;
    while (current) {
        Element* temp = current;
        current = current->next;
        delete temp;
    }
    list.head = list.tail = nullptr;
}

int main() {
    List mainList;      // Input doubly linked list
    List filteredList;  // Output list

    // Populating initial data
    addElement(mainList, "config.ini", 1.2, "2026-01-10", READ);
    addElement(mainList, "passwords.txt", 0.5, "2026-02-15", FORBIDDEN);
    addElement(mainList, "report.docx", 25.4, "2026-03-01", WRITE);
    addElement(mainList, "system.log", 100.0, "2026-04-12", FORBIDDEN);
    addElement(mainList, "private.key", 0.1, "2026-04-14", FORBIDDEN);

    // Printing the input list
    printList(mainList, "INPUT LIST (ALL FILES)");

    // Executing logic: copying forbidden files and getting count
    int count = filterAndCountForbidden(mainList, filteredList);

    // Printing the output list
    printList(filteredList, "OUTPUT LIST (FORBIDDEN ACCESS ONLY)");

    // Displaying the count result
    cout << "\n>>> RESULT: Number of files with forbidden access: " << count << endl;

    // Freeing memory
    clearMemory(mainList);
    clearMemory(filteredList);

    return 0;
}