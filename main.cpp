
#include "data_structures.h"
#include "hash_table.h"
#include "sorting.h"
#include "searching.h"
#include "booking.h"
#include "graph.h"
#include "shortest_path.h"

void menuUtama() {
    clearScreen();

    cout << "==========================================" << endl;
    cout << "       NUSANTARA TOUR & TRAVEL" << endl;
    cout << "       Terminal-Based Application" << endl;
    cout << "==========================================" << endl;
    cout << "  1. Sorting Paket Wisata" << endl;
    cout << "  2. Cari Paket by ID" << endl;
    cout << "  3. Cari Paket by Nama/Harga" << endl;
    cout << "  4. Keranjang Booking & Riwayat" << endl;
    cout << "  5. Rekomendasi Urutan Kunjungan" << endl;
    cout << "  6. Rute Terpendek & Biaya Transportasi" << endl;
    cout << "  7. Jalur Shuttle Bus" << endl;
    cout << "  0. Keluar" << endl;
    cout << "==========================================" << endl;
    cout << "Pilihan: ";
}

int main() {
    vector<PaketWisata> paketData = getPaketData();
    vector<tuple<int, int, int>> edges = getGraphEdges();

    int numVertices = getNumVertices();

    HashTablePaket hashTable;
    hashTable.buildFromData(paketData);

    Graph graph(numVertices);
    graph.buildFromEdges(edges);

    BookingManager bookingManager;

    int choice;

    do {
        menuUtama();
        choice = readInt();

        switch (choice) {
            case 1:
                menuSorting(paketData);
                break;

            case 2: {
                clearScreen();

                cout << "=== FITUR 2: PENCARIAN BY ID (HASH TABLE) ===" << endl;
                cout << "Masukkan ID Paket (201-220): ";

                int id = readInt();

                hashTable.searchAndDisplay(id);

                pressEnter();
                break;
            }

            case 3:
                menuSearching(paketData);
                break;

            case 4:
                menuBooking(paketData, bookingManager);
                break;

            case 5:
                menuGraphTraversal(graph);
                break;

            case 6:
            case 7:
                menuShortestPath(graph);
                break;

            case 0:
                cout << "\nTerima kasih telah menggunakan Nusantara Tour & Travel!" << endl;
                break;

            default:
                cout << "Pilihan tidak valid!" << endl;
                pressEnter();
        }

    } while (choice != 0);

    return 0;
}
