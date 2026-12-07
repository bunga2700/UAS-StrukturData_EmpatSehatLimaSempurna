#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "data_structures.h"

class HashTablePaket {
private:
    static const int TABLE_SIZE = 23;
    vector<PaketWisata>* table;

    int hashFunction(int id) {
        return id % TABLE_SIZE;
    }

public:
    HashTablePaket() {
        table = new vector<PaketWisata>[TABLE_SIZE];
    }

    ~HashTablePaket() {
        delete[] table;
    }

    void insert(PaketWisata paket) {
        table[hashFunction(paket.id)].push_back(paket);
    }

    void buildFromData(vector<PaketWisata>& data) {
        for (int i = 0; i < data.size(); i++) {
            insert(data[i]);
        }
    }

    PaketWisata* searchById(int id) {
        int index = hashFunction(id);
        for (int i = 0; i < table[index].size(); i++) {
            if (table[index][i].id == id) {
                return &table[index][i];
            }
        }
        return nullptr;
    }

    void displayAll() {
        cout << "\n=== SEMUA PAKET WISATA (HASH TABLE) ===" << endl;
        headerPaket();
        for (int i = 0; i < TABLE_SIZE; i++) {
            for (int j = 0; j < table[i].size(); j++) {
                barisPaket(table[i][j]);
            }
        }
        garis('-');
    }

    void searchAndDisplay(int id) {
        PaketWisata* result = searchById(id);
        if (result) {
            cout << "\n=== HASIL PENCARIAN ===" << endl;
            headerPaket();
            barisPaket(*result);
            garis('-');
        } else {
            cout << "\nPaket dengan ID " << id << " tidak ditemukan!" << endl;
        }
    }
};

#endif