#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

struct Pasien {
    int    idAntrian;
    string nama;
    string diagnosa;
    string jamDatang;

    Pasien() : idAntrian(0), nama(""), diagnosa(""), jamDatang("") {}

    Pasien(int id, string n, string d, string jam)
        : idAntrian(id), nama(n), diagnosa(d), jamDatang(jam) {}
};

class AntrianPasien {
private:
    vector<Pasien> data;
    int front, rear, capacity, size;

public:
    AntrianPasien(int cap = 10) : capacity(cap), front(0), rear(-1), size(0) {
        data.resize(capacity);
    }

    bool enqueue(const Pasien& pasien) {
        if (isFull()) {
            cout << "  ANTRIAN PENUH!\n";
            return false;
        }
        rear = (rear + 1) % capacity;
        data[rear] = pasien;
        size++;
        return true;
    }

    bool dequeue() {
        if (isEmpty()) {
            cout << "  ANTRIAN KOSONG!\n";
            return false;
        }
        front = (front + 1) % capacity;
        size--;
        return true;
    }

    Pasien peek() const {
        if (!isEmpty()) return data[front];
        throw runtime_error("Antrian kosong");
    }

    bool isEmpty() const { return size == 0; }
    bool isFull()  const { return size == capacity; }
    int getSize()     const { return size; }
    int getCapacity() const { return capacity; }

    void tampilkanAntrian() const {
        if (isEmpty()) {
            cout << "  Antrian kosong.\n";
            return;
        }

        cout << "\n  ANTRIAN PASIEN AKTIF (" << size << "/" << capacity << ")\n";
        cout << "  --------------------------------------------\n";
        cout << "  No | ID    | Nama             | Diagnosa    | Jam\n";
        cout << "  --------------------------------------------\n";

        int idx = front;
        for (int i = 0; i < size; i++) {
            const auto& p = data[idx];
            cout << "  " << setw(2) << (i+1) << " | "
                 << setw(4) << p.idAntrian << " | "
                 << setw(16) << p.nama << " | "
                 << setw(12) << p.diagnosa << " | "
                 << p.jamDatang << "\n";
            idx = (idx + 1) % capacity;
        }
        cout << "  --------------------------------------------\n";
        cout << "  DEPAN: #" << peek().idAntrian << " " << peek().nama << "\n\n";
    }

    void statistik() const {
        cout << "\n  STATISTIK ANTRIAN\n";
        cout << "  Kapasitas    : " << capacity << " pasien\n";
        cout << "  Saat ini     : " << size << " pasien\n";
        cout << "  Free slot    : " << (capacity - size) << "\n";
        if (!isEmpty()) {
            cout << "  Pasien depan : #" << peek().idAntrian
                 << " (" << peek().nama << ")\n";
        }
    }
};

int generateId() {
    static int counter = 1016;
    return counter++;
}

void garis(char c = '=', int len = 50) {
    cout << "  " << string(len, c) << "\n";
}

void menuTambahPasien(AntrianPasien& antrian) {
    string nama, diagnosa, jam;
    cout << "\n  TAMBAH PASIEN BARU\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "  Nama     : "; getline(cin, nama);
    cout << "  Diagnosa : "; getline(cin, diagnosa);
    cout << "  Jam      : "; getline(cin, jam);

    int id = generateId();
    Pasien baru(id, nama, diagnosa, jam);

    if (antrian.enqueue(baru)) {
        cout << "  Pasien #" << id << " berhasil antri!\n";
    }
}

void menuPanggilPasien(AntrianPasien& antrian) {
    cout << "\n  PANGGIL PASIEN DEPAN\n";
    antrian.tampilkanAntrian();

    if (!antrian.isEmpty()) {
        Pasien dipanggil = antrian.peek();
        cout << "  Memanggil: #" << dipanggil.idAntrian
             << " " << dipanggil.nama << "\n";
        antrian.dequeue();
        cout << "  Pasien keluar antrian!\n";
    } else {
        cout << "  Antrian kosong!\n";
    }
    antrian.tampilkanAntrian();
}

void isiAntrianAwal(AntrianPasien& antrian) {
    Pasien pasiens[] = {
        {1001, "Fayola Deeba",  "Demam",                "07:00"},
        {1002, "Sri Wahyuni",   "Flu",                  "07:25"},
        {1003, "Cantika Vania",   "Batuk",                "07:50"},
        {1004, "Aldi Cahya",   "Sakit Kepala",         "08:05"},
        {1005, "Adinda Clara",   "Diare",                "08:20"},
        {1006, "Audrey Zalfa",   "Hipertensi",           "08:45"},
        {1007, "Alya Aurelisa",    "Diabetes",             "08:55"},
        {1008, "Nabila Ratias",   "Asma",                 "09:15"},
        {1009, "Fatiha Maulida",   "Gastritis",            "09:30"},
        {1010, "Nayla Azzura",   "Anemia",               "09:45"},
        {1011, "Chika Anggrek",   "Patah Tulang",         "10:00"},
        {1012, "Rizqi Dimasa",   "Infeksi",              "10:20"},
        {1013, "Aldi Mulya",   "Bronkitis",            "10:40"},
        {1014, "Annisa Aurelia",   "Migrain",              "10:55"},
        {1015, "Haikal Pratama",   "GERD",                 "11:10"}
    };
    cout << "  [DEMO] Mengisi 15 pasien awal...\n";
    for (int i = 0; i < 15; i++) {
        antrian.enqueue(pasiens[i]); 
    }
    cout << "  [OK] Antrian siap dengan 15 pasien!\n\n";
}

void menuUtama() {
    AntrianPasien antrian(30);

    isiAntrianAwal(antrian);

    int pilihan;

    cout << "\n";
    garis();
    cout << "  SISTEM ANTRIAN PASIEN RSUD\n";
    garis();

    do {
        antrian.statistik();
        antrian.tampilkanAntrian();

        cout << "\n  MENU:\n";
        garis('-', 30);
        cout << "  1. Tambah pasien baru\n"
             << "  2. Panggil pasien depan\n"
             << "  3. Lihat antrian\n"
             << "  4. Statistik\n"
             << "  0. Reset antrian\n"
             << "  9. Keluar\n";
        garis('-', 30);
        cout << "  Pilih: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (pilihan) {
            case 1: menuTambahPasien(antrian); break;
            case 2: menuPanggilPasien(antrian); break;
            case 3: antrian.tampilkanAntrian(); break;
            case 4: antrian.statistik(); break;
            case 0:
                cout << "  Antrian direset!\n";
                antrian = AntrianPasien(30);
                break;
            case 9: cout << "\n  Sistem ditutup.\n"; break;
            default: cout << "  Pilihan tidak valid!\n";
        }

        cout << "\n  Tekan Enter...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();

    } while (pilihan != 9);
}

int main() {
    menuUtama();
}
