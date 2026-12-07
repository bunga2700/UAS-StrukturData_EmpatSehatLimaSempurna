#ifndef SORTING_H
#define SORTING_H

#include "data_structures.h"

void bubbleSortByHarga(vector<PaketWisata>& data) {
    int n = data.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (data[j].harga > data[j + 1].harga) {
                swap(data[j], data[j + 1]);
            }
        }
    }
}

void insertionSortByNama(vector<PaketWisata>& data) {
    int n = data.size();
    for (int i = 1; i < n; i++) {
        PaketWisata key = data[i];
        int j = i - 1;
        while (j >= 0 && data[j].nama > key.nama) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key;
    }
}

void selectionSortByKategoriHarga(vector<PaketWisata>& data) {
    int n = data.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (data[j].kategori < data[minIdx].kategori ||
                (data[j].kategori == data[minIdx].kategori &&
                 data[j].harga < data[minIdx].harga)) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(data[i], data[minIdx]);
        }
    }
}

int partitionByHargaDesc(vector<PaketWisata>& data, int low, int high) {
    int pivot = data[high].harga;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (data[j].harga >= pivot) {
            i++;
            swap(data[i], data[j]);
        }
    }
    swap(data[i + 1], data[high]);
    return i + 1;
}

void quickSortByHargaDesc(vector<PaketWisata>& data, int low, int high) {
    if (low < high) {
        int pi = partitionByHargaDesc(data, low, high);
        quickSortByHargaDesc(data, low, pi - 1);
        quickSortByHargaDesc(data, pi + 1, high);
    }
}

void quickSortByHargaDesc(vector<PaketWisata>& data) {
    quickSortByHargaDesc(data, 0, data.size() - 1);
}

void displayPaket(vector<PaketWisata>& data) {
    cout << endl;
    headerPaket();
    for (int i = 0; i < data.size(); i++) {
        barisPaket(data[i]);
    }
    garis('-');
    cout << "Total: " << data.size() << " paket" << endl;
}

void menuSorting(vector<PaketWisata>& data) {
    clearScreen();
    cout << "=== FITUR 1: SORTING PAKET WISATA ===" << endl;
    cout << "1. Sort by Harga (Ascending)" << endl;
    cout << "2. Sort by Nama (Alfabet)" << endl;
    cout << "3. Sort by Kategori & Harga" << endl;
    cout << "4. Sort by Harga (Descending)" << endl;
    cout << "5. Kembali" << endl;
    cout << "Pilihan: ";

    int choice = readInt();
    vector<PaketWisata> temp = data;

    switch (choice) {
        case 1:
            bubbleSortByHarga(temp);
            cout << "\n--- Hasil Sort by Harga (Ascending) ---" << endl;
            displayPaket(temp);
            break;
        case 2:
            insertionSortByNama(temp);
            cout << "\n--- Hasil Sort by Nama (Alfabet) ---" << endl;
            displayPaket(temp);
            break;
        case 3:
            selectionSortByKategoriHarga(temp);
            cout << "\n--- Hasil Sort by Kategori & Harga ---" << endl;
            displayPaket(temp);
            break;
        case 4:
            quickSortByHargaDesc(temp);
            cout << "\n--- Hasil Sort by Harga (Descending) ---" << endl;
            displayPaket(temp);
            break;
        case 5:
            return;
        default:
            cout << "Pilihan tidak valid!" << endl;
    }
    pressEnter();
}

#endif