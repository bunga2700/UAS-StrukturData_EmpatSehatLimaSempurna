#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <string>
#include <vector>
#include <tuple>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <queue>
#include <stack>
#include <limits>
#include <climits>
#include <cstdlib>

using namespace std;

struct PaketWisata {
    int id;
    string nama;
    string kategori;
    int harga;
};

struct BookingItem {
    int paketId;
    string namaPaket;
    int harga;
    int jumlah;
};

struct RiwayatPemesanan {
    int bookingId;
    vector<BookingItem> items;
    int totalHarga;
    string tanggal;
    string status;
};

struct Edge {
    int to;
    int weight;
};

const int W_ID = 6;
const int W_NAMA = 38;
const int W_KAT = 12;
const int W_HARGA = 16;
const int W_TABEL = W_ID + W_NAMA + W_KAT + W_HARGA;

string formatRupiah(int angka) {
    string s = to_string(angka);
    string result = "";
    int count = 0;

    for (int i = s.length() - 1; i >= 0; i--) {
        result = s[i] + result;
        count++;

        if (count % 3 == 0 && i != 0) {
            result = "." + result;
        }
    }

    return "Rp " + result;
}

void garis(char c = '-', int n = W_TABEL) {
    cout << string(n, c) << endl;
}

void headerPaket() {
    cout << left << setw(W_ID) << "ID"
         << setw(W_NAMA) << "Nama Paket"
         << setw(W_KAT) << "Kategori"
         << right << setw(W_HARGA) << "Harga" << endl;

    garis('-');
}

void barisPaket(const PaketWisata& p) {
    cout << left << setw(W_ID) << p.id
         << setw(W_NAMA) << p.nama
         << setw(W_KAT) << p.kategori
         << right << setw(W_HARGA) << formatRupiah(p.harga)
         << endl;
}

int readInt() {
    int x;

    while (!(cin >> x)) {
        if (cin.eof()) exit(0);

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus berupa angka, coba lagi: ";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnter() {
    cout << "\nTekan Enter untuk kembali...";
    cin.get();
}

vector<PaketWisata> getPaketData() {
    return {
        {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
        {202, "Camping Bukit Holbung", "Alam", 200000},
        {203, "Snorkeling Pulau Weh", "Alam", 350000},
        {204, "Sunrise Gunung Sibayak", "Alam", 175000},
        {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
        {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
        {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
        {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
        {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
        {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
        {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
        {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
        {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
        {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
        {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
        {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
        {217, "Wahana Air Waterpark", "Hiburan", 100000},
        {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
        {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
        {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
    };
}

vector<tuple<int,int,int>> getGraphEdges() {
    return {
        {0, 1, 5}, {0, 2, 3}, {0, 4, 7},
        {1, 3, 4}, {1, 4, 6}, {1, 5, 6},
        {2, 4, 2}, {2, 6, 9},
        {3, 5, 3}, {3, 7, 8},
        {4, 5, 5}, {4, 6, 5}, {4, 8, 6},
        {5, 7, 4}, {5, 9, 7},
        {6, 8, 3},
        {7, 9, 2},
        {8, 9, 5}
    };
}

int getNumVertices() {
    return 10;
}

#endif
