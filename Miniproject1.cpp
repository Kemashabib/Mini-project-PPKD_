#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

const int MAKS_PINJAM = 2;

struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
};

struct Siswa {
    string nomor;
    vector<string> pinjaman; 
};


int cariBuku(const vector<Buku>& daftar, const string& id) {
    for (size_t i = 0; i < daftar.size(); i++)
        if (daftar[i].id == id) return (int)i;
    return -1;
}

void tampilMenu() {
    cout << "\nPilihan menu:\n"
         << "  1. Lihat tabel ('T')\n"
         << "  2. Lihat pinjaman saya ('S')\n"
         << "  3. Pinjam buku ('P')\n"
         << "  4. Kembalikan buku ('K')\n"
         << "  5. Keluar ('L')\n"
         << "Your input: ";
}

void tampilTabel(const vector<Buku>& daftar) {
    cout << "\nID | JUDUL  | PENGARANG  | PENERBIT  | TERSEDIA\n";
    cout << "-----------------------------------------------\n";
    for (const Buku& b : daftar) {
        cout << b.id << " | " << b.judul << " | " << b.pengarang << " | "
             << b.penerbit << " | " << (b.tersedia ? 1 : 0) << "\n";
    }
}

void lihatPinjaman(const Siswa& s) {
    if (s.pinjaman.empty()) {
        cout << "\nNomor siswa " << s.nomor << " tidak sedang meminjam buku\n";
        return;
    }
    cout << "\nNomor siswa " << s.nomor << " sedang meminjam buku ";
    for (size_t i = 0; i < s.pinjaman.size(); i++) {
        if (i > 0) cout << ", ";
        cout << s.pinjaman[i];
    }
    cout << "\n";
}

void pinjamBuku(vector<Buku>& daftar, Siswa& s) {
    if ((int)s.pinjaman.size() >= MAKS_PINJAM) {
        cout << "\nAnda sudah meminjam " << MAKS_PINJAM
             << " buku, tidak bisa meminjam lagi\n";
        return;
    }
    string id;
    cout << "\nTulis ID buku yang akan dipinjam:\nYour input: ";
    cin >> id;

    int idx = cariBuku(daftar, id);
    if (idx == -1) {
        cout << "\nMohon maaf buku " << id << " tidak ada di dalam daftar\n";
    } else if (!daftar[idx].tersedia) {
        cout << "\nMohon maaf buku sedang dipinjam.\n";
    } else {
        daftar[idx].tersedia = false;
        s.pinjaman.push_back(id);
        cout << "\nSiswa " << s.nomor << " telah berhasil meminjam buku " << id << "\n";
    }
}

void kembalikanBuku(vector<Buku>& daftar, Siswa& s) {
    string id;
    cout << "\nTulis ID buku yang akan dikembalikan:\nYour input: ";
    cin >> id;

    for (size_t i = 0; i < s.pinjaman.size(); i++) {
        if (s.pinjaman[i] == id) {
            daftar[cariBuku(daftar, id)].tersedia = true;
            s.pinjaman.erase(s.pinjaman.begin() + i);
            cout << "\nSiswa " << s.nomor << " telah berhasil mengembalikan buku " << id << "\n";
            return;
        }
    }
    cout << "\nBuku " << id << " tidak ada di daftar pinjaman Anda\n";
}

int main() {
    vector<Buku> daftar = {
        {"01", "judul1", "pengarang1", "penerbit1", true},
        {"02", "judul2", "pengarang2", "penerbit2", false},
        {"03", "judul3", "pengarang3", "penerbit3", false},
        {"04", "judul4", "pengarang4", "penerbit4", false},
    };

    
    Siswa siswa = {"007", {"02", "04"}};

    cout << "Selamat datang di perpustakaan sekolah!";

    bool jalan = true;
    while (jalan) {
        tampilMenu();
        string input;
        cin >> input;
        char pilihan = toupper(input[0]);
        if (input.size() != 1) pilihan = '?';

        switch (pilihan) {
            case 'T': tampilTabel(daftar); break;
            case 'S': lihatPinjaman(siswa); break;
            case 'P': pinjamBuku(daftar, siswa); break;
            case 'K': kembalikanBuku(daftar, siswa); break;
            case 'L':
                cout << "\nProgram ditutup\n\nTerima kasih\n";
                jalan = false;
                break;
            default:
                cout << "\nInput tidak ada di pilihan menu\n";
        }
    }
    return 0;
}