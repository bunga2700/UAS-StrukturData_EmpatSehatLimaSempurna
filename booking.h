#ifndef BOOKING_H
#define BOOKING_H

#include "data_structures.h"

class BookingManager {
private:
    static const int RIWAYAT_SIZE = 10;
    vector<BookingItem> keranjang;
    vector<RiwayatPemesanan> riwayat;
    vector<RiwayatPemesanan>* riwayatHash;
    int nextBookingId;

    int hashBookingId(int id) {
        return id % RIWAYAT_SIZE;
    }

    void tampilkanItem(RiwayatPemesanan& r) {
        const int W_NAMA_ITEM = 38;
        const int W_JML_ITEM = 9;
        const int W_HARGA_ITEM = 16;

        cout << left << setw(W_NAMA_ITEM) << "Nama Paket"
             << right << setw(W_JML_ITEM) << "Jumlah"
             << setw(W_HARGA_ITEM) << "Subtotal" << endl;

        cout << string(W_NAMA_ITEM + W_JML_ITEM + W_HARGA_ITEM, '-') << endl;

        for (int j = 0; j < r.items.size(); j++) {
            cout << left << setw(W_NAMA_ITEM) << r.items[j].namaPaket
                 << right << setw(W_JML_ITEM) << r.items[j].jumlah
                 << setw(W_HARGA_ITEM)
                 << formatRupiah(r.items[j].harga * r.items[j].jumlah)
                 << endl;
        }

        cout << string(W_NAMA_ITEM + W_JML_ITEM + W_HARGA_ITEM, '-') << endl;

        cout << left << setw(W_NAMA_ITEM + W_JML_ITEM) << "TOTAL"
             << right << setw(W_HARGA_ITEM)
             << formatRupiah(r.totalHarga) << endl;
    }

public:
    BookingManager() : nextBookingId(1) {
        riwayatHash = new vector<RiwayatPemesanan>[RIWAYAT_SIZE];
    }

    ~BookingManager() {
        delete[] riwayatHash;
    }

    void tambahKeKeranjang(PaketWisata paket, int jumlah = 1) {
        for (int i = 0; i < keranjang.size(); i++) {
            if (keranjang[i].paketId == paket.id) {
                keranjang[i].jumlah += jumlah;

                cout << "Jumlah " << paket.nama << " diperbarui menjadi "
                     << keranjang[i].jumlah << endl;
                return;
            }
        }

        BookingItem item;
        item.paketId = paket.id;
        item.namaPaket = paket.nama;
        item.harga = paket.harga;
        item.jumlah = jumlah;

        keranjang.push_back(item);

        cout << paket.nama << " ditambahkan ke keranjang!" << endl;
    }

    void hapusDariKeranjang(int paketId) {
        for (int i = 0; i < keranjang.size(); i++) {
            if (keranjang[i].paketId == paketId) {
                cout << keranjang[i].namaPaket
                     << " dihapus dari keranjang." << endl;

                keranjang.erase(keranjang.begin() + i);
                return;
            }
        }

        cout << "Paket tidak ditemukan di keranjang!" << endl;
    }

    void tampilkanKeranjang() {
        if (keranjang.empty()) {
            cout << "\nKeranjang kosong!" << endl;
            return;
        }

        const int W_NAMA_B = 38;
        const int W_JML = 9;
        const int W_HARGA_B = 16;
        const int W_SUB = 16;

        const int W = W_ID + W_NAMA_B + W_HARGA_B + W_JML + W_SUB;

        cout << "\n=== KERANJANG BOOKING ===" << endl;

        cout << left << setw(W_ID) << "ID"
             << setw(W_NAMA_B) << "Nama Paket"
             << right << setw(W_HARGA_B) << "Harga"
             << setw(W_JML) << "Jumlah"
             << setw(W_SUB) << "Subtotal" << endl;

        garis('-', W);

        int total = 0;

        for (int i = 0; i < keranjang.size(); i++) {
            int subtotal = keranjang[i].harga * keranjang[i].jumlah;
            total += subtotal;

            cout << left << setw(W_ID) << keranjang[i].paketId
                 << setw(W_NAMA_B) << keranjang[i].namaPaket
                 << right << setw(W_HARGA_B)
                 << formatRupiah(keranjang[i].harga)
                 << setw(W_JML) << keranjang[i].jumlah
                 << setw(W_SUB) << formatRupiah(subtotal)
                 << endl;
        }

        garis('-', W);

        cout << left << setw(W - W_SUB) << "TOTAL"
             << right << setw(W_SUB) << formatRupiah(total)
             << endl;
    }

    void checkout() {
        if (keranjang.empty()) {
            cout << "Keranjang kosong! Tidak bisa checkout." << endl;
            return;
        }

        RiwayatPemesanan baru;
        baru.bookingId = nextBookingId++;
        baru.items = keranjang;
        baru.status = "Confirmed";
        baru.tanggal = "06-12-2026";

        int total = 0;

        for (int i = 0; i < keranjang.size(); i++) {
            total += keranjang[i].harga * keranjang[i].jumlah;
        }

        baru.totalHarga = total;

        riwayatHash[hashBookingId(baru.bookingId)].push_back(baru);
        riwayat.push_back(baru);

        cout << "\n=== BOOKING BERHASIL! ===" << endl;
        cout << "Booking ID : " << baru.bookingId << endl;
        cout << "Total      : " << formatRupiah(total) << endl;
        cout << "Status     : Confirmed" << endl;

        keranjang.clear();
    }

    void tampilkanRiwayat() {
        if (riwayat.empty()) {
            cout << "\nBelum ada riwayat pemesanan." << endl;
            return;
        }

        cout << "\n=== RIWAYAT PEMESANAN ===" << endl;

        for (int i = 0; i < riwayat.size(); i++) {
            RiwayatPemesanan& r = riwayat[i];

            cout << "\n--- Booking ID: " << r.bookingId
                 << " | Tanggal: " << r.tanggal
                 << " | Status: " << r.status << " ---" << endl;

            tampilkanItem(r);
        }
    }

    void cariRiwayat(int bookingId) {
        int index = hashBookingId(bookingId);

        for (int i = 0; i < riwayatHash[index].size(); i++) {
            RiwayatPemesanan& r = riwayatHash[index][i];

            if (r.bookingId == bookingId) {
                cout << "\n=== DETAIL BOOKING #" << r.bookingId << " ===" << endl;
                cout << "Tanggal : " << r.tanggal << endl;
                cout << "Status  : " << r.status << endl;

                tampilkanItem(r);
                return;
            }
        }

        cout << "Booking ID " << bookingId << " tidak ditemukan!" << endl;
    }

    void hapusPaketDariDaftar(vector<PaketWisata>& data, int id) {
        for (int i = 0; i < data.size(); i++) {
            if (data[i].id == id) {
                cout << "Paket " << data[i].nama
                     << " dihapus dari daftar." << endl;

                data.erase(data.begin() + i);
                return;
            }
        }

        cout << "ID paket tidak ditemukan!" << endl;
    }

    void clearKeranjang() {
        keranjang.clear();
        cout << "Keranjang dikosongkan." << endl;
    }
};

void menuBooking(vector<PaketWisata>& data, BookingManager& bm) {
    clearScreen();

    cout << "=== FITUR 4: KERANJANG BOOKING & RIWAYAT ===" << endl;
    cout << "1. Tambah Paket ke Keranjang" << endl;
    cout << "2. Tampilkan Keranjang" << endl;
    cout << "3. Hapus dari Keranjang" << endl;
    cout << "4. Checkout / Konfirmasi" << endl;
    cout << "5. Tampilkan Riwayat Pemesanan" << endl;
    cout << "6. Cari Riwayat by Booking ID" << endl;
    cout << "7. Hapus Paket dari Daftar" << endl;
    cout << "8. Kembali" << endl;
    cout << "Pilihan: ";

    int choice = readInt();

    switch (choice) {
        case 1: {
            cout << "Masukkan ID paket: ";
            int id = readInt();

            cout << "Masukkan jumlah: ";
            int jumlah = readInt();

            PaketWisata* found = nullptr;

            for (int i = 0; i < data.size(); i++) {
                if (data[i].id == id) {
                    found = &data[i];
                    break;
                }
            }

            if (found && jumlah > 0) {
                bm.tambahKeKeranjang(*found, jumlah);
            } else if (!found) {
                cout << "Paket tidak ditemukan!" << endl;
            } else {
                cout << "Jumlah harus lebih dari 0!" << endl;
            }

            break;
        }

        case 2:
            bm.tampilkanKeranjang();
            break;

        case 3: {
            cout << "Masukkan ID paket yang dihapus: ";
            bm.hapusDariKeranjang(readInt());
            break;
        }

        case 4:
            bm.checkout();
            break;

        case 5:
            bm.tampilkanRiwayat();
            break;

        case 6: {
            cout << "Masukkan Booking ID: ";
            bm.cariRiwayat(readInt());
            break;
        }

        case 7: {
            cout << "Masukkan ID paket yang dihapus dari daftar: ";
            bm.hapusPaketDariDaftar(data, readInt());
            break;
        }

        case 8:
            return;

        default:
            cout << "Pilihan tidak valid!" << endl;
    }

    pressEnter();
}

#endif
