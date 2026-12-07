#ifndef SEARCHING_H
#define SEARCHING_H

#include "data_structures.h"
#include "sorting.h"

string toLowerStr(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

int linearSearchByNama(vector<PaketWisata>& data, string keyword) {
    string key = toLowerStr(keyword);
    for (int i = 0; i < data.size(); i++) {
        if (toLowerStr(data[i].nama).find(key) != string::npos) {
            return i;
        }
    }
    return -1;
}

vector<int> linearSearchAllByNama(vector<PaketWisata>& data, string keyword) {
    vector<int> results;
    string key = toLowerStr(keyword);
    for (int i = 0; i < data.size(); i++) {
        if (toLowerStr(data[i].nama).find(key) != string::npos) {
            results.push_back(i);
        }
    }
    return results;
}

int binarySearchByHarga(vector<PaketWisata>& data, int harga) {
    int low = 0, high = data.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (data[mid].harga == harga) {
            return mid;
        } else if (data[mid].harga < harga) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int binarySearchHargaTerdekat(vector<PaketWisata>& data, int harga) {
    int low = 0, high = data.size() - 1;
    int closest = 0;
    int minDiff = INT_MAX;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int diff = abs(data[mid].harga - harga);

        if (diff < minDiff) {
            minDiff = diff;
            closest = mid;
        }

        if (data[mid].harga < harga) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return closest;
}

void menuSearching(vector<PaketWisata>& data) {
    clearScreen();
    cout << "=== FITUR 3: SEARCHING PAKET WISATA ===" << endl;
    cout << "1. Cari berdasarkan Nama Destinasi" << endl;
    cout << "2. Cari berdasarkan Harga" << endl;
    cout << "3. Cari Harga Terdekat" << endl;
    cout << "4. Kembali" << endl;
    cout << "Pilihan: ";

    int choice = readInt();

    switch (choice) {
        case 1: {
            cout << "Masukkan kata kunci nama destinasi: ";
            string keyword;
            getline(cin, keyword);

            vector<int> results = linearSearchAllByNama(data, keyword);
            if (results.empty()) {
                cout << "Tidak ada paket yang ditemukan!" << endl;
            } else {
                cout << "\nDitemukan " << results.size() << " paket:\n" << endl;
                headerPaket();
                for (int i = 0; i < results.size(); i++) {
                    barisPaket(data[results[i]]);
                }
                garis('-');
            }
            break;
        }
        case 2: {
            vector<PaketWisata> sorted = data;
            bubbleSortByHarga(sorted);

            cout << "Masukkan harga yang dicari: ";
            int harga = readInt();

            int idx = binarySearchByHarga(sorted, harga);
            if (idx != -1) {
                cout << endl;
                headerPaket();
                barisPaket(sorted[idx]);
                garis('-');
            } else {
                cout << "Harga tidak ditemukan secara exact!" << endl;
            }
            break;
        }
        case 3: {
            vector<PaketWisata> sorted = data;
            bubbleSortByHarga(sorted);

            cout << "Masukkan budget harga: ";
            int budget = readInt();

            int idx = binarySearchHargaTerdekat(sorted, budget);
            cout << "\nPaket dengan harga terdekat:\n" << endl;
            headerPaket();
            barisPaket(sorted[idx]);
            garis('-');
            break;
        }
        case 4:
            return;
        default:
            cout << "Pilihan tidak valid!" << endl;
    }
    pressEnter();
}

#endif