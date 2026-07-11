#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

void clearScreen() {
	
    system("cls");   
    
}


// ============================================================
//  HELPER
// ============================================================


void garis(int n = 40) {
	
    for (int i = 0; i < n; i++) cout << '=';
    cout << endl;
    
}

// Ubah int ke string secara manual 

string intToStr(int n) {
	
    if (n == 0) return "0";

    string hasil = "";
    bool negatif = (n < 0);
    if (negatif) n = -n;

    while (n > 0) {
    	
        char digit = '0' + (n % 10); // ambil digit terakhir
        hasil = digit + hasil;        // tempel di depan
        n = n / 10;                   // buang digit terakhir
        
    }

    if (negatif) hasil = "-" + hasil;
    return hasil;
    
}


// ============================================================
//  FUNGSI TERBILANG (Rupiah)
// ============================================================


string satuanStr(int n) {
	
    string satuan[] = {"", "Satu", "Dua", "Tiga", "Empat", "Lima",
                       "Enam", "Tujuh", "Delapan", "Sembilan", "Sepuluh",
                       "Sebelas", "Dua Belas", "Tiga Belas", "Empat Belas",
                       "Lima Belas", "Enam Belas", "Tujuh Belas", "Delapan Belas",
                       "Sembilan Belas"};
    if (n < 20) return satuan[n];
    
    string puluhan[] = {"", "", "Dua Puluh", "Tiga Puluh", "Empat Puluh",
                        "Lima Puluh", "Enam Puluh", "Tujuh Puluh", "Delapan Puluh",
                        "Sembilan Puluh"};
    string hasil = puluhan[n / 10];
    if (n % 10 != 0) hasil += " " + satuan[n % 10];
    
    return hasil;
    
}

// Helper rekursi tanpa akhiran "Rupiah"

string terbilangHelper(long long n) {
	
    if (n == 0) return "";
    string hasil = "";
    
    if (n >= 1000000000LL) {
        long long milyar = n / 1000000000LL;
        if (milyar == 1) hasil += "Satu Milyar ";
        else             hasil += terbilangHelper(milyar) + " Milyar ";
        n %= 1000000000LL;
    }
    
    if (n >= 1000000) {
        long long juta = n / 1000000;
        if (juta == 1) hasil += "Satu Juta ";
        else           hasil += terbilangHelper(juta) + " Juta ";
        n %= 1000000;
    }
    
    if (n >= 1000) {
        long long ribu = n / 1000;
        if (ribu == 1) hasil += "Seribu ";
        else           hasil += terbilangHelper(ribu) + " Ribu ";
        n %= 1000;
    }
    
    if (n >= 100) {
        long long ratus = n / 100;
        if (ratus == 1) hasil += "Seratus ";
        else            hasil += satuanStr((int)ratus) + " Ratus ";
        n %= 100;
    }
    
    if (n > 0) hasil += satuanStr((int)n) + " ";
    while (!hasil.empty() && hasil[hasil.size() - 1] == ' ') hasil.erase(hasil.size() - 1);
    
    return hasil;
    
}

string terbilang(long long n) {
	
    if (n == 0) return "Nol Rupiah";
    return terbilangHelper(n) + " Rupiah";
    
}


// ============================================================
//  CLASS: SistemPasien
// ============================================================


struct DataPasien {
	
    string id;
    string nama;
    char   jenisKelamin;
    string tanggalLahir;
    int    umur;
    string golonganDarah;
    string alamat;
    
};

class SistemPasien {
	
private:
	
    DataPasien daftar[100];
    int jumlah;

public:
	
    SistemPasien() { jumlah = 0; }

    void tambahPasien() {
    	
        if (jumlah >= 100) { cout << "Data pasien penuh!\n"; return; }
        DataPasien p;
        
        cout << "\n--- Tambah Pasien ---\n";
        cout << "ID Pasien          : "; cin >> p.id;
        cin.ignore();
        cout << "Nama               : "; getline(cin, p.nama);
        cout << "Jenis Kelamin (L/P): "; cin >> p.jenisKelamin;
        cin.ignore();
        cout << "Tanggal Lahir      : "; getline(cin, p.tanggalLahir);
        cout << "Umur               : "; cin >> p.umur;
        cin.ignore();
        cout << "Golongan Darah     : "; getline(cin, p.golonganDarah);
        cout << "Alamat             : "; getline(cin, p.alamat);
        daftar[jumlah] = p;
        jumlah++;
        cout << "Data pasien berhasil ditambahkan!\n";
        
    }

    void tampilDaftar() {
    	
        garis();
        cout << setw(12) << left << "ID"
             << setw(20) << "Nama"
             << setw(5)  << "JK"
             << setw(10) << "Umur"
             << setw(6)  << "Gol."
             << "Alamat\n";
             
        garis();
        for (int i = 0; i < jumlah; i++) {
            cout << setw(12) << daftar[i].id
                 << setw(20) << daftar[i].nama
                 << setw(5)  << daftar[i].jenisKelamin
                 << setw(10) << daftar[i].umur
                 << setw(6)  << daftar[i].golonganDarah
                 << daftar[i].alamat << "\n";
                 
        }
        if (jumlah == 0) cout << "(Belum ada data pasien)\n";
        garis();
        
    }

    DataPasien* cariPasien(const string& id) {
    	
        for (int i = 0; i < jumlah; i++)
            if (daftar[i].id == id) return &daftar[i];
            
        return NULL;
        
    }

    void cariDanTampil() {
    	
        string id;
        cout << "Masukkan ID Pasien: "; cin >> id;
        DataPasien* p = cariPasien(id);
        if (p != NULL) {
        	
            garis();
            cout << "ID            : " << p->id           << "\n"
                 << "Nama          : " << p->nama          << "\n"
                 << "Jenis Kelamin : " << p->jenisKelamin  << "\n"
                 << "Tanggal Lahir : " << p->tanggalLahir  << "\n"
                 << "Umur          : " << p->umur           << "\n"
                 << "Gol. Darah    : " << p->golonganDarah << "\n"
                 << "Alamat        : " << p->alamat         << "\n";
            garis();
            
        } else {
            cout << "Pasien dengan ID " << id << " tidak ditemukan.\n";
            
        }
        
    }

    void urutkanNama() {
    	
        for (int i = 0; i < jumlah - 1; i++)
            for (int j = 0; j < jumlah - i - 1; j++)
                if (daftar[j].nama > daftar[j+1].nama)
                    swap(daftar[j], daftar[j+1]);
        cout << "Data pasien berhasil diurutkan berdasarkan nama!\n";
        
    }

    void menu() {
    	
        int pilihan;
        
        do {
            cout << "\n=== MENU SISTEM PASIEN ===\n"
                 << "1. Tambah Pasien\n"
                 << "2. Daftar Pasien\n"
                 << "3. Cari Pasien\n"
                 << "4. Urutkan Data\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;
            
            clearScreen();
            
            switch (pilihan) {
                case 1: tambahPasien();  break;
                case 2: tampilDaftar();  break;
                case 3: cariDanTampil(); break;
                case 4: urutkanNama();   break;
                case 0: break;
                default: cout << "Pilihan salah!\n";
                
            }
            
        } while (pilihan != 0);
        
    }

    int getJumlah() const { return jumlah; }
    DataPasien* getDaftar() { return daftar; }
    
};


// ============================================================
//  CLASS: SistemPelayananUmum
// ============================================================


struct DataLayanan {
	
    string idPasien;
    string nama;
    string keluhan;
    string jenisRawat;
    int    hariRawat;
    int    biaya;
    bool   sudahBayar;
    
};


class SistemPelayananUmum {
	
private:
	
    DataLayanan daftar[100];
    int jumlah;

    int hitungBiaya(const string& rawat, int hari) {
        if (rawat == "rawat inap")  return 500000 * hari;
        if (rawat == "rawat jalan") return 150000;
        return 0;
        
    }

public:
	
    SistemPelayananUmum() { jumlah = 0; }

    void tambahLayanan(SistemPasien& sp) {
    	
        if (jumlah >= 100) { cout << "Data layanan penuh!\n"; return; }
        DataLayanan d;
        d.sudahBayar = false;
        d.hariRawat  = 0;

        cout << "\n--- Tambah Layanan Umum ---\n";
        cout << "ID Pasien: "; cin >> d.idPasien;

        DataPasien* p = sp.cariPasien(d.idPasien);
        if (p == NULL) { cout << "ID pasien tidak ditemukan!\n"; return; }
        d.nama = p->nama;

        cin.ignore();
        cout << "Keluhan   : "; getline(cin, d.keluhan);

        cout << "Jenis Rawat\n"
             << "1. Rawat Inap  (Rp 500.000/hari)\n"
             << "2. Rawat Jalan (Rp 150.000)\n"
             << "Pilih: ";
        int j; cin >> j;
        d.jenisRawat = (j == 1) ? "rawat inap" : "rawat jalan";

        if (j == 1) {
        	
            cout << "Jumlah Hari Rawat Inap: "; cin >> d.hariRawat;
        } else {
            d.hariRawat = 1;
            
        }

        d.biaya = hitungBiaya(d.jenisRawat, d.hariRawat);
        cout << "Biaya     : Rp " << d.biaya << "\n";

        daftar[jumlah] = d;
        jumlah++;
        cout << "Data layanan berhasil ditambahkan!\n";
        
    }

    void tampilDaftar() {
    	
        garis();
        cout << setw(12) << left << "ID Pasien"
             << setw(20) << "Nama"
             << setw(15) << "Jenis Rawat"
             << setw(10) << "Biaya"
             << "Status\n";
             
        garis();
        for (int i = 0; i < jumlah; i++) {
            cout << setw(12) << daftar[i].idPasien
                 << setw(20) << daftar[i].nama
                 << setw(15) << daftar[i].jenisRawat
                 << setw(10) << daftar[i].biaya
                 << (daftar[i].sudahBayar ? "Lunas" : "Belum") << "\n";
                 
        }
        if (jumlah == 0) cout << "(Belum ada data layanan)\n";
        garis();
        
    }

    void cariLayanan() {
    	
        string id; cout << "ID Pasien: "; cin >> id;
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idPasien == id) {
                garis(30);
                
                cout << "ID      : " << daftar[i].idPasien  << "\n"
                     << "Nama    : " << daftar[i].nama       << "\n"
                     << "Keluhan : " << daftar[i].keluhan    << "\n"
                     << "Rawat   : " << daftar[i].jenisRawat << "\n"
                     << "Biaya   : Rp " << daftar[i].biaya   << "\n"
                     << "Status  : " << (daftar[i].sudahBayar ? "Lunas" : "Belum Bayar") << "\n";
                garis(30);
                
                return;
                
            }
            
        }
        cout << "Data tidak ditemukan.\n";
        
    }

    void prosesPembayaran() {
    	
        string id; cout << "ID Pasien: "; cin >> id;
        
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idPasien == id) {
                if (daftar[i].sudahBayar) { cout << "Sudah lunas!\n"; return; }
                cout << "\n--- STRUK PEMBAYARAN LAYANAN ---\n"
                     << "Nama      : " << daftar[i].nama       << "\n"
                     << "Rawat     : " << daftar[i].jenisRawat << "\n"
                     << "Total     : Rp " << daftar[i].biaya   << "\n"
                     << "Terbilang : " << terbilang(daftar[i].biaya) << "\n";
                     
                int bayar;
                
                cout << "Bayar   : Rp "; cin >> bayar;
                if (bayar >= daftar[i].biaya) {
                    cout << "Kembali : Rp " << (bayar - daftar[i].biaya) << "\n";
                    cout << "Pembayaran berhasil. Terima kasih!\n";
                    daftar[i].sudahBayar = true;
                } else {
                    cout << "Uang kurang Rp " << (daftar[i].biaya - bayar) << "!\n";
                    
                }
                return;
                
            }
            
        }
        cout << "Data tidak ditemukan.\n";
        
    }

    void menu(SistemPasien& sp) {
    	
        int pilihan;
        
        do {
            cout << "\n=== MENU LAYANAN UMUM ===\n"
                 << "1. Tambah Data Layanan\n"
                 << "2. Daftar Layanan\n"
                 << "3. Cari Data\n"
                 << "4. Proses Pembayaran\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;
            
            clearScreen();
            
            switch (pilihan) {
                case 1: tambahLayanan(sp);  break;
                case 2: tampilDaftar();     break;
                case 3: cariLayanan();      break;
                case 4: prosesPembayaran(); break;
                case 0: break;
                default: cout << "Pilihan salah!\n";
                
            }
            
        } while (pilihan != 0);
        
    }

    int getTotalPemasukan() {
    	
        int total = 0;
        
        for (int i = 0; i < jumlah; i++)
            if (daftar[i].sudahBayar) total += daftar[i].biaya;
            
        return total;
        
    }

    // Getter untuk struk
    
    int getJumlah() { return jumlah; }
    DataLayanan* getDaftar() { return daftar; }
    
};


// ============================================================
//  CLASS: SistemLaboratorium
// ============================================================


struct DataLab {
	
    string idPasien;
    string namaPasien;
    string jenisLab;
    string hasil;
    int    biaya;
    bool   sudahBayar;
    
};

class SistemLaboratorium {
	
private:
	
    DataLab daftar[100];
    int jumlah;

    int hitungBiayaLab(const string& jenis) {
        if (jenis == "Darah Lengkap") return 150000;
        if (jenis == "Urine")         return  80000;
        if (jenis == "Rontgen")       return 200000;
        if (jenis == "CT Scan")       return 500000;
        return 100000;
        
    }

public:
	
    SistemLaboratorium() { jumlah = 0; }

    void tambahDataLab(SistemPasien& sp) {
    	
        if (jumlah >= 100) { cout << "Data lab penuh!\n"; return; }
        DataLab d;
        d.sudahBayar = false;

        cout << "\n--- Tambah Data Lab ---\n";
        cout << "ID Pasien: "; cin >> d.idPasien;
        DataPasien* p = sp.cariPasien(d.idPasien);
        if (p == NULL) { cout << "Pasien tidak ditemukan!\n"; return; }
        d.namaPasien = p->nama;

        cout << "Jenis Lab:\n"
             << "1. Darah Lengkap (Rp 150.000)\n"
             << "2. Urine         (Rp  80.000)\n"
             << "3. Rontgen       (Rp 200.000)\n"
             << "4. CT Scan       (Rp 500.000)\n"
             << "Pilih: ";
        int j; cin >> j;
        string pilJenis[4];
        pilJenis[0] = "Darah Lengkap";
        pilJenis[1] = "Urine";
        pilJenis[2] = "Rontgen";
        pilJenis[3] = "CT Scan";
        d.jenisLab = (j >= 1 && j <= 4) ? pilJenis[j-1] : "Lainnya";
        d.biaya    = hitungBiayaLab(d.jenisLab);

        cin.ignore();
        cout << "Hasil Lab : "; getline(cin, d.hasil);

        daftar[jumlah] = d;
        jumlah++;
        cout << "Data lab berhasil ditambahkan!\n";
        
    }

    void cariDataLab() {
    	
        string id; cout << "ID Pasien: "; cin >> id;
        bool ada = false;
        
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idPasien == id) {
                garis(35);
                cout << "ID Pasien : " << daftar[i].idPasien  << "\n"
                     << "Nama      : " << daftar[i].namaPasien << "\n"
                     << "Jenis Lab : " << daftar[i].jenisLab   << "\n"
                     << "Hasil     : " << daftar[i].hasil       << "\n"
                     << "Biaya     : Rp " << daftar[i].biaya   << "\n"
                     << "Status    : " << (daftar[i].sudahBayar ? "Lunas" : "Belum") << "\n";
                garis(35);
                ada = true;
                
            }
            
        }
        if (!ada) cout << "Data tidak ditemukan.\n";
        
    }

    void laporanDataLab() {
    	
        garis(45);
        cout << setw(12) << left << "ID Pasien"
             << setw(20) << "Nama"
             << setw(15) << "Jenis Lab"
             << "Biaya\n";
             
        garis(45);
        for (int i = 0; i < jumlah; i++) {
            cout << setw(12) << daftar[i].idPasien
                 << setw(20) << daftar[i].namaPasien
                 << setw(15) << daftar[i].jenisLab
                 << "Rp " << daftar[i].biaya << "\n";
                 
        }
        if (jumlah == 0) cout << "(Belum ada data lab)\n";
        garis(45);
        
    }

    void bayarLab() {
    	
        string id; cout << "ID Pasien: "; cin >> id;
        
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idPasien == id && !daftar[i].sudahBayar) {
                cout << "Biaya Lab (" << daftar[i].jenisLab << "): Rp " << daftar[i].biaya << "\n";
                cout << "Terbilang : " << terbilang(daftar[i].biaya) << "\n";
                int bayar; cout << "Bayar: Rp "; cin >> bayar;
                if (bayar >= daftar[i].biaya) {
                    cout << "Kembali: Rp " << (bayar - daftar[i].biaya) << "\nPembayaran berhasil!\n";
                    daftar[i].sudahBayar = true;
                } else {
                    cout << "Uang kurang!\n";
                    
                }
                return;
                
            }
            
        }
        cout << "Data tidak ditemukan atau sudah lunas.\n";
        
    }

    void menu(SistemPasien& sp) {
    	
        int pilihan;
        
        do {
            cout << "\n=== MENU SISTEM LABORATORIUM ===\n"
                 << "1. Tambah Data Lab\n"
                 << "2. Cari Data Lab\n"
                 << "3. Laporan Data Lab\n"
                 << "4. Bayar Lab\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;
            
            clearScreen();
            
            switch (pilihan) {
                case 1: tambahDataLab(sp); break;
                case 2: cariDataLab();     break;
                case 3: laporanDataLab();  break;
                case 4: bayarLab();        break;
                case 0: break;
                default: cout << "Pilihan salah!\n";
                
            }
            
        } while (pilihan != 0);
        
    }

    int getTotalPemasukan() {
    	
        int total = 0;
        for (int i = 0; i < jumlah; i++)
            if (daftar[i].sudahBayar) total += daftar[i].biaya;
            
        return total;
        
    }

    // Getter untuk struk
    
    int getJumlah() { return jumlah; }
    DataLab* getDaftar() { return daftar; }
    
};


// ============================================================
//  CLASS: Obat
// ============================================================


struct DataObat {
	
    string id;
    string nama;
    int    stok;
    int    harga;
    
};

// Untuk mencatat pembelian obat per pasien

struct PembelianObatPasien {
	
    string idPasien;
    string idObat;
    string namaObat;
    int    qty;
    int    totalHarga;
    
};

class Obat {
	
private:
	
    DataObat daftar[100];
    int jumlah;

    // Riwayat pembelian obat per pasien
    
    PembelianObatPasien riwayatBeli[200];
    int jumlahBeli;

public:
	
    Obat() {
    	
        jumlah = 0;
        jumlahBeli = 0;
        daftar[0].id = "OBT001"; daftar[0].nama = "Paracetamol 500mg"; daftar[0].stok = 100; daftar[0].harga =  5000;
        daftar[1].id = "OBT002"; daftar[1].nama = "Amoxicillin 500mg"; daftar[1].stok =  80; daftar[1].harga = 12000;
        daftar[2].id = "OBT003"; daftar[2].nama = "Vitamin C 1000mg";  daftar[2].stok = 150; daftar[2].harga =  8000;
        daftar[3].id = "OBT004"; daftar[3].nama = "Antasida";          daftar[3].stok =  60; daftar[3].harga = 10000;
        jumlah = 4;
        
    }

    void tambahObat() {
    	
        if (jumlah >= 100) { cout << "Data obat penuh!\n"; return; }
        DataObat o;
        
        cout << "ID Obat   : "; cin >> o.id;
        cin.ignore();
        cout << "Nama Obat : "; getline(cin, o.nama);
        cout << "Stok      : "; cin >> o.stok;
        cout << "Harga     : "; cin >> o.harga;
        daftar[jumlah] = o;
        jumlah++;
        cout << "Obat berhasil ditambahkan!\n";
        
    }

    void daftarObat() {
    	
        garis(50);
        cout << setw(10) << left << "ID"
             << setw(25) << "Nama Obat"
             << setw(8)  << "Stok"
             << "Harga\n";
             
        garis(50);
        for (int i = 0; i < jumlah; i++) {
            cout << setw(10) << daftar[i].id
                 << setw(25) << daftar[i].nama
                 << setw(8)  << daftar[i].stok
                 << "Rp " << daftar[i].harga << "\n";
                 
        }
        if (jumlah == 0) cout << "(Belum ada data obat)\n";
        garis(50);
        
    }

    int cariObat(const string& id) {
    	
        for (int i = 0; i < jumlah; i++)
            if (daftar[i].id == id) return i;
            
        return -1;
        
    }

    bool beliObat(const string& id, int jumlahBeli_, int& totalHarga, const string& idPasien = "") {
    	
        int idx = cariObat(id);
        
        if (idx == -1) { cout << "Obat tidak ditemukan!\n"; return false; }
        if (daftar[idx].stok < jumlahBeli_) { cout << "Stok tidak cukup!\n"; return false; }
        daftar[idx].stok -= jumlahBeli_;
        totalHarga = daftar[idx].harga * jumlahBeli_;
        cout << daftar[idx].nama << " x" << jumlahBeli_ << " -> Rp " << totalHarga << "\n";
        
        // Simpan riwayat
        
        if (jumlahBeli < 200) {
            riwayatBeli[jumlahBeli].idPasien   = idPasien;
            riwayatBeli[jumlahBeli].idObat     = id;
            riwayatBeli[jumlahBeli].namaObat   = daftar[idx].nama;
            riwayatBeli[jumlahBeli].qty        = jumlahBeli_;
            riwayatBeli[jumlahBeli].totalHarga = totalHarga;
            jumlahBeli++;
            
        }
        return true;
        
    }

    string getNamaObat(const string& id) {
    	
        int idx = cariObat(id);
        return (idx != -1) ? daftar[idx].nama : "?";
        
    }

    // Getter pembelian obat per pasien
    
    int getJumlahBeli() { return jumlahBeli; }
    PembelianObatPasien* getRiwayatBeli() { return riwayatBeli; }

    void menu() {
    	
        int pilihan;
        
        do {
            cout << "\n=== MENU OBAT ===\n"
                 << "1. Daftar Obat\n"
                 << "2. Tambah Obat\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;
            
            clearScreen();
            
            switch (pilihan) {
                case 1: daftarObat(); break;
                case 2: tambahObat(); break;
                case 0: break;
                default: cout << "Pilihan salah!\n";
                
            }
            
        } 
		while (pilihan != 0);
		
    }
    
};


// ============================================================
//  CLASS: SistemKasir
// ============================================================


struct Transaksi {
	
    string jenis;
    string keterangan;
    int    jumlah;
    
};

class SistemKasir {
	
private:
	
    Transaksi riwayat[200];
    int jumlahTransaksi;

public:
	
    SistemKasir() { jumlahTransaksi = 0; }

    void tambahTransaksi(const string& jenis, const string& ket, int jml) {
    	
        if (jumlahTransaksi < 200) {
            riwayat[jumlahTransaksi].jenis      = jenis;
            riwayat[jumlahTransaksi].keterangan = ket;
            riwayat[jumlahTransaksi].jumlah     = jml;
            jumlahTransaksi++;
            
        }
        
    }

    void beliObatKasir(Obat& obat) {
    	
        cout << "\n--- Pembelian Obat (Kasir) ---\n";
        string idPasien;
        cout << "ID Pasien: "; cin >> idPasien;
        obat.daftarObat();
        string id; int qty;
        cout << "ID Obat  : "; cin >> id;
        cout << "Jumlah   : "; cin >> qty;
        
        int harga = 0;
        
        if (obat.beliObat(id, qty, harga, idPasien)) {
            int bayar;
            cout << "Total     : Rp " << harga << "\n";
            cout << "Terbilang : " << terbilang(harga) << "\n";
            cout << "Bayar    : Rp "; cin >> bayar;
            if (bayar >= harga) {
                cout << "Kembali  : Rp " << (bayar - harga) << "\nTerima kasih!\n";
                tambahTransaksi("Obat", obat.getNamaObat(id) + " x" + intToStr(qty), harga);
            } else {
                cout << "Uang kurang Rp " << (harga - bayar) << "!\n";
                
            }
            
        }
        
    }

    void cetakStruk(SistemPasien& sp, SistemPelayananUmum& spu, SistemLaboratorium& slab, Obat& obat) {
    	
        string id;
        cout << "Masukkan ID Pasien: "; cin >> id;

        DataPasien* p = sp.cariPasien(id);
        if (p == NULL) { cout << "Pasien tidak ditemukan!\n"; return; }

        // Ambil tanggal hari ini (statis, bisa diganti input)
        
        string tanggal;
        cout << "Tanggal : "; cin.ignore(); getline(cin, tanggal);
        
        clearScreen();

        int grandTotal = 0;

        // Header
        
        cout << "\n";
        garis(60);
        cout << setw(30) << right << "RSUD YOGYAKARTA\n";
        cout << "   Jl. Ki Ageng Pemanahan No.1-6, Sorosutan, Umbulharjo\n";
        cout << "   Kota Yogyakarta, DIY 55162\n";
        garis(60);
        cout << "           RINGKASAN BIAYA PELAYANAN PASIEN\n";
        garis(60);


        // Data pasien
        
        cout << left;
        cout << "ID Pasien      : " << p->id << setw(25) << " " << "Tanggal : " << tanggal << "\n";
        cout << "Nama           : " << p->nama << "\n";
        cout << "Jenis Kelamin  : " << (p->jenisKelamin == 'L' || p->jenisKelamin == 'l' ? "LAKI-LAKI" : "PEREMPUAN") << "\n";
        cout << "Tanggal Lahir  : " << p->tanggalLahir << "\n";
        cout << "Umur           : " << p->umur << " Tahun\n";
        cout << "Gol. Darah     : " << p->golonganDarah << "\n";
        cout << "Alamat         : " << p->alamat << "\n";
        garis(60);


        // Biaya Layanan Umum
        
        bool adaLayanan = false;
        DataLayanan* daftarLayanan = spu.getDaftar();
        int jmlLayanan = spu.getJumlah();
        
        for (int i = 0; i < jmlLayanan; i++) {
            if (daftarLayanan[i].idPasien == id) {
                if (!adaLayanan) {
                    cout << "Biaya Layanan Umum :\n";
                    adaLayanan = true;
                }
                
                string label = "";
                if (daftarLayanan[i].jenisRawat == "rawat inap")
                    label = "Rawat Inap (" + intToStr(daftarLayanan[i].hariRawat) + " HARI x Rp 500.000)";
                else
                    label = "Rawat Jalan (Konsultasi Umum)";
                cout << " - " << left << setw(40) << label
                     << "Rp " << right << setw(10) << daftarLayanan[i].biaya << "\n";
                cout << " - Keluhan : " << daftarLayanan[i].keluhan << "\n";
                grandTotal += daftarLayanan[i].biaya;
                
            }
            
        }
        if (adaLayanan) garis(60);
        

        // Biaya Laboratorium
        
        bool adaLab = false;
        DataLab* daftarLab = slab.getDaftar();
        int jmlLab = slab.getJumlah();
        for (int i = 0; i < jmlLab; i++) {
            if (daftarLab[i].idPasien == id) {
                if (!adaLab) {
                    cout << "Biaya Laboratorium :\n";
                    adaLab = true;
                }
                
                cout << " - " << left << setw(40) << daftarLab[i].jenisLab
                     << "Rp " << right << setw(10) << daftarLab[i].biaya << "\n";
                cout << " - Hasil Lab : " << daftarLab[i].hasil << "\n";
                grandTotal += daftarLab[i].biaya;
                
            }
            
        }
        if (adaLab) garis(60);
        

        // Biaya Obat-obatan
        
        bool adaObat = false;
        PembelianObatPasien* riwayat = obat.getRiwayatBeli();
        int jmlBeli = obat.getJumlahBeli();
        
        for (int i = 0; i < jmlBeli; i++) {
            if (riwayat[i].idPasien == id) {
                if (!adaObat) {
                    cout << "Biaya Obat-obatan :\n";
                    adaObat = true;
                }
                
                string labelObat = riwayat[i].idObat + " " + riwayat[i].namaObat + " x" + intToStr(riwayat[i].qty);
                cout << " - " << left << setw(40) << labelObat
                     << "Rp " << right << setw(10) << riwayat[i].totalHarga << "\n";
                grandTotal += riwayat[i].totalHarga;
                
            }
            
        }
        if (adaObat) garis(60);

        // Grand Total
        
        cout << left << setw(44) << "Grand Total"
             << "Rp " << right << setw(10) << grandTotal << "\n";
        garis(60);
        cout << "TERBILANG : " << terbilang(grandTotal) << "\n";
        garis(60);
        cout << "\nTekan Enter untuk kembali ke menu...";
        cin.ignore(); cin.get();
        
    }

    void semuaTransaksi() {
    	
        garis(50);
        cout << setw(5)  << left << "No"
             << setw(12) << "Jenis"
             << setw(28) << "Keterangan"
             << "Jumlah\n";
        garis(50);
        
        int total = 0;
        
        for (int i = 0; i < jumlahTransaksi; i++) {
            cout << setw(5)  << (i+1)
                 << setw(12) << riwayat[i].jenis
                 << setw(28) << riwayat[i].keterangan
                 << "Rp " << riwayat[i].jumlah << "\n";
            total += riwayat[i].jumlah;
        }
        
        if (jumlahTransaksi == 0) cout << "(Belum ada transaksi)\n";
        garis(50);
        cout << "TOTAL PEMASUKAN : Rp " << total << "\n";
        cout << "TERBILANG       : " << terbilang(total) << "\n";
        garis(50);
        
    }

    void menu(Obat& obat, SistemPelayananUmum& spu, SistemLaboratorium& slab, SistemPasien& sp) {
    	
        int pilihan;
        
        do {
            cout << "\n=== MENU KASIR ===\n"
                 << "1. Pembelian Obat\n"
                 << "2. Semua Transaksi\n"
                 << "3. Total Pemasukan\n"
                 << "4. Cetak Struk Pasien\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;
            
            clearScreen();
            
            switch (pilihan) {
                case 1: beliObatKasir(obat); break;
                case 2: semuaTransaksi();    break;
                case 3:
                    cout << "\n--- Total Pemasukan ---\n"
                         << "Layanan Umum  : Rp " << spu.getTotalPemasukan()  << "\n"
                         << "Laboratorium  : Rp " << slab.getTotalPemasukan() << "\n"
                         << "----------------------\n"
                         << "Grand Total   : Rp "
                         << (spu.getTotalPemasukan() + slab.getTotalPemasukan()) << "\n"
                         << "Terbilang     : "
                         << terbilang(spu.getTotalPemasukan() + slab.getTotalPemasukan()) << "\n";
                    break;
                case 4: cetakStruk(sp, spu, slab, obat); break;
                case 0: break;
                default: cout << "Pilihan salah!\n";
                
        	}
        	
        } 
		while (pilihan != 0);
		
    }
    
};


// ============================================================
//  CLASS: Dokter
// ============================================================


struct DataDokter {
	
    string id;
    string nama;
    string spesialisasi;
    string hariPraktek;
    string jamPraktek;
    int    biayaKonsultasi;
    bool   aktif;
    
};

class Dokter {
	
private:
	
    DataDokter daftar[50];
    int jumlah;

public:
	
    Dokter() {
    	
        jumlah = 0;
        
        // Data awal dokter (seed data)
        
        daftar[0].id = "DOK001"; daftar[0].nama = "dr. Andi Wijaya";
        daftar[0].spesialisasi = "Umum"; daftar[0].hariPraktek = "Senin-Jumat";
        daftar[0].jamPraktek = "08.00-12.00"; daftar[0].biayaKonsultasi = 75000;
        daftar[0].aktif = true;

        daftar[1].id = "DOK002"; daftar[1].nama = "dr. Sri Lestari, Sp.A";
        daftar[1].spesialisasi = "Anak"; daftar[1].hariPraktek = "Senin, Rabu, Jumat";
        daftar[1].jamPraktek = "13.00-16.00"; daftar[1].biayaKonsultasi = 150000;
        daftar[1].aktif = true;

        daftar[2].id = "DOK003"; daftar[2].nama = "dr. Budi Santoso, Sp.PD";
        daftar[2].spesialisasi = "Penyakit Dalam"; daftar[2].hariPraktek = "Selasa, Kamis";
        daftar[2].jamPraktek = "09.00-14.00"; daftar[2].biayaKonsultasi = 200000;
        daftar[2].aktif = true;

        daftar[3].id = "DOK004"; daftar[3].nama = "dr. Maya Putri, Sp.OG";
        daftar[3].spesialisasi = "Kandungan"; daftar[3].hariPraktek = "Senin-Sabtu";
        daftar[3].jamPraktek = "10.00-15.00"; daftar[3].biayaKonsultasi = 250000;
        daftar[3].aktif = true;

        jumlah = 4;
        
    }

    void tambahDokter() {
    	
        if (jumlah >= 50) { cout << "Data dokter penuh!\n"; return; }
        DataDokter d;
        d.aktif = true;
        
        cout << "\n--- Tambah Data Dokter ---\n";
        cout << "ID Dokter        : "; cin >> d.id;
        cin.ignore();
        cout << "Nama Dokter      : "; getline(cin, d.nama);
        cout << "Spesialisasi     : "; getline(cin, d.spesialisasi);
        cout << "Hari Praktek     : "; getline(cin, d.hariPraktek);
        cout << "Jam Praktek      : "; getline(cin, d.jamPraktek);
        cout << "Biaya Konsultasi : "; cin >> d.biayaKonsultasi;
        daftar[jumlah] = d;
        jumlah++;
        cout << "Data dokter berhasil ditambahkan!\n";
        
    }

    void tampilDaftar() {
    	
        garis(70);
        cout << setw(8)  << left << "ID"
             << setw(22) << "Nama"
             << setw(15) << "Spesialisasi"
             << setw(15) << "Jadwal"
             << "Biaya\n";
        garis(70);
        
        for (int i = 0; i < jumlah; i++) {
            if (!daftar[i].aktif) continue;
            cout << setw(8)  << daftar[i].id
                 << setw(22) << daftar[i].nama
                 << setw(15) << daftar[i].spesialisasi
                 << setw(15) << daftar[i].hariPraktek
                 << "Rp " << daftar[i].biayaKonsultasi << "\n";
                 
        }
        if (jumlah == 0) cout << "(Belum ada data dokter)\n";
        garis(70);
        
    }

    DataDokter* cariDokter(const string& id) {
        for (int i = 0; i < jumlah; i++)
            if (daftar[i].id == id && daftar[i].aktif) return &daftar[i];
            
        return NULL;
        
    }

    void cariDanTampil() {
    	
        string id;
        cout << "Masukkan ID Dokter: "; cin >> id;
        DataDokter* d = cariDokter(id);
        
        if (d != NULL) {
            garis(40);
            cout << "ID            : " << d->id              << "\n"
                 << "Nama          : " << d->nama             << "\n"
                 << "Spesialisasi  : " << d->spesialisasi     << "\n"
                 << "Hari Praktek  : " << d->hariPraktek      << "\n"
                 << "Jam Praktek   : " << d->jamPraktek       << "\n"
                 << "Biaya         : Rp " << d->biayaKonsultasi << "\n";
            garis(40);
        } else {
            cout << "Dokter dengan ID " << id << " tidak ditemukan.\n";
            
        }
        
    }

    void updateJadwal() {
    	
        string id;
        cout << "Masukkan ID Dokter: "; cin >> id;
        DataDokter* d = cariDokter(id);
        if (d == NULL) { cout << "Dokter tidak ditemukan!\n"; return; }
        cin.ignore();
        cout << "Hari Praktek Baru : "; getline(cin, d->hariPraktek);
        cout << "Jam Praktek Baru  : "; getline(cin, d->jamPraktek);
        cout << "Jadwal dokter berhasil diperbarui!\n";
        
    }

    void nonaktifkanDokter() {
    	
        string id;
        cout << "Masukkan ID Dokter: "; cin >> id;
        DataDokter* d = cariDokter(id);
        if (d == NULL) { cout << "Dokter tidak ditemukan!\n"; return; }
        d->aktif = false;
        cout << "Dokter " << d->nama << " dinonaktifkan dari daftar praktek.\n";
        
    }

    void menu() {
    	
        int pilihan;
        
        do {
            cout << "\n=== MENU DATA DOKTER ===\n"
                 << "1. Tambah Dokter\n"
                 << "2. Daftar Dokter\n"
                 << "3. Cari Dokter\n"
                 << "4. Update Jadwal Praktek\n"
                 << "5. Nonaktifkan Dokter\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;
            
            clearScreen();
            
            switch (pilihan) {
                case 1: tambahDokter();      break;
                case 2: tampilDaftar();      break;
                case 3: cariDanTampil();     break;
                case 4: updateJadwal();      break;
                case 5: nonaktifkanDokter(); break;
                case 0: break;
                default: cout << "Pilihan salah!\n";
                
            }
        } 
		while (pilihan != 0);
		
    }

    int getJumlah() const { return jumlah; }
    DataDokter* getDaftar() { return daftar; }
    
};


// ============================================================
//  CLASS: RiwayatMedis
// ============================================================


struct DataRiwayat {

    string idPasien;
    string namaPasien;
    string tanggal;
    string idDokter;
    string namaDokter;
    string diagnosa;
    string catatan;

};

class RiwayatMedis {

private:

    DataRiwayat daftar[200];
    int jumlah;

public:

    RiwayatMedis() { jumlah = 0; }

    void tambahRiwayat(SistemPasien& sp, Dokter& dok) {

        if (jumlah >= 200) { cout << "Data riwayat medis penuh!\n"; return; }
        DataRiwayat r;

        cout << "\n--- Tambah Riwayat Medis ---\n";
        cout << "ID Pasien : "; cin >> r.idPasien;
        DataPasien* p = sp.cariPasien(r.idPasien);
        if (p == NULL) { cout << "Pasien tidak ditemukan!\n"; return; }
        r.namaPasien = p->nama;

        cout << "ID Dokter : "; cin >> r.idDokter;
        DataDokter* d = dok.cariDokter(r.idDokter);
        if (d == NULL) { cout << "Dokter tidak ditemukan!\n"; return; }
        r.namaDokter = d->nama;

        cin.ignore();
        cout << "Tanggal Periksa (dd/mm/yyyy): "; getline(cin, r.tanggal);
        cout << "Diagnosa                    : "; getline(cin, r.diagnosa);
        cout << "Catatan Tambahan            : "; getline(cin, r.catatan);

        daftar[jumlah] = r;
        jumlah++;
        cout << "Riwayat medis berhasil disimpan!\n";

    }

    void tampilRiwayatPasien() {

        string id;
        cout << "Masukkan ID Pasien: "; cin >> id;
        bool ada = false;
        garis(60);
        cout << "RIWAYAT MEDIS PASIEN (ID: " << id << ")\n";
        garis(60);

        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idPasien == id) {
                cout << "Tanggal  : " << daftar[i].tanggal   << "\n"
                     << "Dokter   : " << daftar[i].namaDokter << "\n"
                     << "Diagnosa : " << daftar[i].diagnosa   << "\n"
                     << "Catatan  : " << daftar[i].catatan    << "\n";
                garis(40);
                ada = true;

            }

        }
        if (!ada) cout << "(Belum ada riwayat medis untuk pasien ini)\n";

    }

    void tampilSemuaRiwayat() {

        garis(80);
        cout << setw(10) << left << "ID Psn"
             << setw(20) << "Nama Pasien"
             << setw(12) << "Tanggal"
             << setw(20) << "Dokter"
             << "Diagnosa\n";
        garis(80);

        for (int i = 0; i < jumlah; i++) {
            cout << setw(10) << daftar[i].idPasien
                 << setw(20) << daftar[i].namaPasien
                 << setw(12) << daftar[i].tanggal
                 << setw(20) << daftar[i].namaDokter
                 << daftar[i].diagnosa << "\n";

        }
        if (jumlah == 0) cout << "(Belum ada data riwayat medis)\n";
        garis(80);

    }

    void cariRiwayatByDokter(Dokter& dok) {

        string idDokter;
        cout << "Masukkan ID Dokter: "; cin >> idDokter;
        DataDokter* d = dok.cariDokter(idDokter);
        if (d == NULL) { cout << "Dokter tidak ditemukan!\n"; return; }

        bool ada = false;
        garis(60);
        cout << "PASIEN YANG DITANGANI OLEH " << d->nama << "\n";
        garis(60);

        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idDokter == idDokter) {
                cout << "- " << daftar[i].namaPasien << " (" << daftar[i].tanggal
                     << ") - " << daftar[i].diagnosa << "\n";
                ada = true;

            }

        }
        if (!ada) cout << "(Belum ada pasien yang ditangani)\n";
        garis(60);

    }

    void menu(SistemPasien& sp, Dokter& dok) {

        int pilihan;

        do {
            cout << "\n=== MENU RIWAYAT MEDIS ===\n"
                 << "1. Tambah Riwayat Medis\n"
                 << "2. Riwayat Medis per Pasien\n"
                 << "3. Semua Riwayat Medis\n"
                 << "4. Riwayat per Dokter\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: tambahRiwayat(sp, dok);     break;
                case 2: tampilRiwayatPasien();       break;
                case 3: tampilSemuaRiwayat();        break;
                case 4: cariRiwayatByDokter(dok);    break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        }
		while (pilihan != 0);

    }
    int getJumlah() const { return jumlah; }

};


// ============================================================
//  CLASS: Kamar (Rawat Inap)
// ============================================================


struct DataKamar {

    string idKamar;
    string tipeKamar;     // VIP, Kelas 1, Kelas 2, Kelas 3
    int    tarifPerHari;
    bool   terisi;
    string idPasien;
    string namaPasien;
    string tanggalMasuk;

};

class Kamar {

private:

    DataKamar daftar[60];
    int jumlah;

    int tarifByTipe(const string& tipe) {
        if (tipe == "VIP")     return 1000000;
        if (tipe == "Kelas 1") return  600000;
        if (tipe == "Kelas 2") return  400000;
        if (tipe == "Kelas 3") return  250000;
        return 250000;

    }

public:

    Kamar() {
        jumlah = 0;
        // Seed data kamar
        string tipe[4] = {"VIP", "Kelas 1", "Kelas 2", "Kelas 3"};
        int kodeAwal = 1;

        for (int t = 0; t < 4; t++) {
            for (int n = 0; n < 3; n++) {
                daftar[jumlah].idKamar      = "K" + intToStr(kodeAwal);
                daftar[jumlah].tipeKamar    = tipe[t];
                daftar[jumlah].tarifPerHari = tarifByTipe(tipe[t]);
                daftar[jumlah].terisi       = false;
                jumlah++;
                kodeAwal++;

            }

        }

    }

    void tampilDaftarKamar() {

        garis(75);
        cout << setw(8)  << left << "ID"
             << setw(12) << "Tipe"
             << setw(15) << "Tarif/Hari"
             << setw(10) << "Status"
             << "Pasien\n";
        garis(75);

        for (int i = 0; i < jumlah; i++) {
            cout << setw(8)  << daftar[i].idKamar
                 << setw(12) << daftar[i].tipeKamar
                 << "Rp " << setw(12) << daftar[i].tarifPerHari
                 << setw(10) << (daftar[i].terisi ? "Terisi" : "Kosong")
                 << (daftar[i].terisi ? daftar[i].namaPasien : "-") << "\n";

        }
        garis(75);

    }

    void cekKetersediaan() {

        cout << "\n--- Ketersediaan Kamar ---\n";
        string tipe[4] = {"VIP", "Kelas 1", "Kelas 2", "Kelas 3"};

        for (int t = 0; t < 4; t++) {
            int kosong = 0, total = 0;
            for (int i = 0; i < jumlah; i++) {
                if (daftar[i].tipeKamar == tipe[t]) {
                    total++;
                    if (!daftar[i].terisi) kosong++;

                }

            }
            cout << tipe[t] << " : " << kosong << " kosong dari " << total << " kamar\n";

        }

    }

    void tingkatHunianKamar() {

        int totalKamar = jumlah;
        int terisi = 0;
        for (int i = 0; i < jumlah; i++)
            if (daftar[i].terisi) terisi++;

        double persentase = (totalKamar > 0) ? (terisi * 100.0 / totalKamar) : 0.0;

        cout << "\n--- Tingkat Hunian Kamar (BOR) ---\n";
        cout << "Total Kamar      : " << totalKamar << "\n";
        cout << "Kamar Terisi     : " << terisi << "\n";
        cout << "Kamar Kosong     : " << (totalKamar - terisi) << "\n";
        cout << fixed << setprecision(1);
        cout << "Tingkat Hunian   : " << persentase << " %\n";
        cout.unsetf(ios::fixed);

        // Visualisasi sederhana batang okupansi

        int panjangBatang = (int)(persentase / 5); // skala per 5%
        cout << "Okupansi: [";
        for (int i = 0; i < 20; i++) {
            if (i < panjangBatang) cout << '#';
            else cout << '-';

        }

        cout << "]\n";
    }

    void hunianPerTipeKamar() {

        string tipe[4] = {"VIP", "Kelas 1", "Kelas 2", "Kelas 3"};
        cout << "\n--- Hunian per Tipe Kamar ---\n";

        for (int t = 0; t < 4; t++) {
            int total = 0, terisi = 0;
            for (int i = 0; i < jumlah; i++) {
                if (daftar[i].tipeKamar == tipe[t]) {
                    total++;
                    if (daftar[i].terisi) terisi++;

                }

            }
            double persen = (total > 0) ? (terisi * 100.0 / total) : 0.0;
            cout << setw(10) << left << tipe[t] << ": " << terisi << "/" << total
                 << " terisi (" << fixed << setprecision(0) << persen << "%)\n";
            cout.unsetf(ios::fixed);

        }

    }

    void checkIn(SistemPasien& sp) {
    
	    string idKamar, idPasien;
        cout << "ID Kamar  : "; cin >> idKamar;
        int idx = -1;
        for (int i = 0; i < jumlah; i++)
            if (daftar[i].idKamar == idKamar) { idx = i; break; }
        if (idx == -1) { cout << "Kamar tidak ditemukan!\n"; return; }
        if (daftar[idx].terisi) { cout << "Kamar sudah terisi!\n"; return; }

        cout << "ID Pasien : "; cin >> idPasien;
        DataPasien* p = sp.cariPasien(idPasien);
        if (p == NULL) { cout << "Pasien tidak ditemukan!\n"; return; }

        cin.ignore();
        cout << "Tanggal Masuk (dd/mm/yyyy): "; getline(cin, daftar[idx].tanggalMasuk);

        daftar[idx].terisi     = true;
        daftar[idx].idPasien   = idPasien;
        daftar[idx].namaPasien = p->nama;
        cout << "Check-in berhasil. " << p->nama << " masuk ke kamar "
             << daftar[idx].idKamar << " (" << daftar[idx].tipeKamar << ")\n";

    }

    void checkOut() {

        string idKamar;
        cout << "ID Kamar     : "; cin >> idKamar;
        int idx = -1;
        for (int i = 0; i < jumlah; i++)
            if (daftar[i].idKamar == idKamar) { idx = i; break; }
        if (idx == -1) { cout << "Kamar tidak ditemukan!\n"; return; }
        if (!daftar[idx].terisi) { cout << "Kamar ini kosong!\n"; return; }

        int lamaInap;
        cout << "Lama Inap (hari): "; cin >> lamaInap;
        int totalBiaya = lamaInap * daftar[idx].tarifPerHari;

        cout << "\n--- STRUK RAWAT INAP ---\n"
             << "Pasien     : " << daftar[idx].namaPasien   << "\n"
             << "Kamar      : " << daftar[idx].idKamar << " (" << daftar[idx].tipeKamar << ")\n"
             << "Lama Inap  : " << lamaInap << " hari\n"
             << "Tarif/Hari : Rp " << daftar[idx].tarifPerHari << "\n"
             << "Total      : Rp " << totalBiaya << "\n"
             << "Terbilang  : " << terbilang(totalBiaya) << "\n";

        daftar[idx].terisi = false;
        daftar[idx].idPasien = "";
        daftar[idx].namaPasien = "";
        cout << "Check-out berhasil. Kamar " << idKamar << " kini kosong.\n";

    }

    void menu(SistemPasien& sp) {

        int pilihan;

        do {
            cout << "\n=== MENU KAMAR / RAWAT INAP ===\n"
                 << "1. Daftar Kamar\n"
                 << "2. Cek Ketersediaan\n"
                 << "3. Check-In Pasien\n"
                 << "4. Check-Out & Hitung Biaya\n"
                 << "5. Tingkat Hunian Kamar (BOR)\n"
                 << "6. Hunian per Tipe Kamar\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: tampilDaftarKamar();   break;
                case 2: cekKetersediaan();     break;
                case 3: checkIn(sp);           break;
                case 4: checkOut();            break;
                case 5: tingkatHunianKamar();  break;
                case 6: hunianPerTipeKamar();  break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        } while (pilihan != 0);

    }

    int getJumlah() const { return jumlah; }

};


// ============================================================
//  CLASS: Antrian
// ============================================================


struct DataAntrian {

    int    noAntrian;
    string idPasien;
    string namaPasien;
    string poli;       // tujuan: Umum, Anak, Gigi, dst
    string status;     // Menunggu, Dipanggil, Selesai

};

class Antrian {

private:

    DataAntrian daftar[100];
    int jumlah;
    int noTerakhir;

public:

    Antrian() { jumlah = 0; noTerakhir = 0; }

    void ambilNomorAntrian(SistemPasien& sp) {

        if (jumlah >= 100) { cout << "Antrian penuh untuk hari ini!\n"; return; }
        string idPasien;
        cout << "ID Pasien     : "; cin >> idPasien;
        DataPasien* p = sp.cariPasien(idPasien);
        if (p == NULL) { cout << "Pasien tidak ditemukan!\n"; return; }

        DataAntrian a;
        noTerakhir++;
        a.noAntrian   = noTerakhir;
        a.idPasien    = idPasien;
        a.namaPasien  = p->nama;
        cin.ignore();
        cout << "Poli Tujuan   : "; getline(cin, a.poli);
        a.status = "Menunggu";

        daftar[jumlah] = a;
        jumlah++;
        cout << "Nomor antrian Anda: " << a.noAntrian << " (Poli " << a.poli << ")\n";

    }

    void tampilAntrian() {

        garis(60);
        cout << setw(5)  << left << "No"
             << setw(20) << "Nama Pasien"
             << setw(15) << "Poli"
             << "Status\n";
        garis(60);

        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].status == "Selesai") continue;
            cout << setw(5)  << daftar[i].noAntrian
                 << setw(20) << daftar[i].namaPasien
                 << setw(15) << daftar[i].poli
                 << daftar[i].status << "\n";

        }
        garis(60);

    }

    void panggilAntrian() {

        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].status == "Menunggu") {
                daftar[i].status = "Dipanggil";
                cout << ">>> Nomor antrian " << daftar[i].noAntrian
                     << " (" << daftar[i].namaPasien << ") dipersilakan ke poli "
                     << daftar[i].poli << " <<<\n";

                return;

            }

        }
        cout << "Tidak ada antrian yang menunggu.\n";

    }

    void selesaikanAntrian() {

        int no;
        
        cout << "Nomor antrian yang selesai dilayani: "; cin >> no;
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].noAntrian == no) {
                daftar[i].status = "Selesai";
                cout << "Antrian nomor " << no << " ditandai selesai.\n";

                return;

            }

        }
        cout << "Nomor antrian tidak ditemukan.\n";

    }

    void resetAntrianHarian() {

        jumlah = 0;
        noTerakhir = 0;
        cout << "Antrian harian telah direset.\n";

    }

    void menu(SistemPasien& sp) {

        int pilihan;

        do {
            cout << "\n=== MENU ANTRIAN PASIEN ===\n"
                 << "1. Ambil Nomor Antrian\n"
                 << "2. Tampilkan Antrian\n"
                 << "3. Panggil Antrian Berikutnya\n"
                 << "4. Tandai Antrian Selesai\n"
                 << "5. Reset Antrian Harian\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: ambilNomorAntrian(sp); break;
                case 2: tampilAntrian();       break;
                case 3: panggilAntrian();      break;
                case 4: selesaikanAntrian();   break;
                case 5: resetAntrianHarian();  break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        }
		while (pilihan != 0);

    }
    int getJumlah() const { return jumlah; }

};


// ============================================================
//  CLASS: LaporanKeuangan
// ============================================================


class LaporanKeuangan {

public:

    void rekapPerKategori(SistemPelayananUmum& spu, SistemLaboratorium& slab, Obat& obat) {
        int totalLayanan = spu.getTotalPemasukan();
        int totalLab     = slab.getTotalPemasukan();

        int totalObat = 0;
        PembelianObatPasien* riwayat = obat.getRiwayatBeli();
        for (int i = 0; i < obat.getJumlahBeli(); i++)
            totalObat += riwayat[i].totalHarga;

        int grandTotal = totalLayanan + totalLab + totalObat;

        garis(50);
        cout << "REKAP PEMASUKAN PER KATEGORI\n";
        garis(50);
        cout << setw(25) << left << "Layanan Umum"  << "Rp " << totalLayanan << "\n";
        cout << setw(25) << left << "Laboratorium"  << "Rp " << totalLab     << "\n";
        cout << setw(25) << left << "Obat-obatan"   << "Rp " << totalObat    << "\n";
        garis(50);
        cout << setw(25) << left << "GRAND TOTAL"   << "Rp " << grandTotal   << "\n";
        cout << "Terbilang : " << terbilang(grandTotal) << "\n";
        garis(50);

    }

    void grafikPemasukan(SistemPelayananUmum& spu, SistemLaboratorium& slab, Obat& obat) {

        int totalLayanan = spu.getTotalPemasukan();
        int totalLab     = slab.getTotalPemasukan();

        int totalObat = 0;
        PembelianObatPasien* riwayat = obat.getRiwayatBeli();
        for (int i = 0; i < obat.getJumlahBeli(); i++)
            totalObat += riwayat[i].totalHarga;

        int maksimum = totalLayanan;
        if (totalLab  > maksimum) maksimum = totalLab;
        if (totalObat > maksimum) maksimum = totalObat;
        if (maksimum == 0) { cout << "Belum ada data pemasukan untuk digrafikkan.\n"; return; }

        cout << "\n--- GRAFIK PEMASUKAN (skala batang) ---\n";
        string label[3]  = {"Layanan Umum", "Laboratorium", "Obat-obatan"};
        int    nilai[3]  = {totalLayanan, totalLab, totalObat};

        for (int i = 0; i < 3; i++) {
            int panjangBatang = (maksimum > 0) ? (nilai[i] * 30 / maksimum) : 0;
            cout << setw(15) << left << label[i] << "| ";
            for (int j = 0; j < panjangBatang; j++) cout << '#';
            cout << " Rp " << nilai[i] << "\n";

        }

    }

    void laporanLengkap(SistemPelayananUmum& spu, SistemLaboratorium& slab, Obat& obat, SistemKasir& kasir) {

        clearScreen();
        garis(50);
        cout << "         LAPORAN KEUANGAN LENGKAP\n";
        garis(50);
        rekapPerKategori(spu, slab, obat);
        grafikPemasukan(spu, slab, obat);
        cout << "\n--- Riwayat Transaksi Kasir ---\n";
        kasir.semuaTransaksi();

    }

    void estimasiPendapatanPerDokter(Dokter& dok, RiwayatMedis& riwayat) {

        DataDokter* daftarDokter = dok.getDaftar();
        int jmlDokter = dok.getJumlah();

        garis(65);
        cout << "ESTIMASI PENDAPATAN KONSULTASI PER DOKTER\n";
        garis(65);
        cout << setw(22) << left << "Nama Dokter"
             << setw(12) << "Jumlah Psn"
             << "Estimasi Pendapatan\n";
        garis(65);

        int grandTotal = 0;
        for (int i = 0; i < jmlDokter; i++) {
            int jumlahPasien = riwayat.getJumlah(); // estimasi
            int estimasi = jumlahPasien * daftarDokter[i].biayaKonsultasi;
            grandTotal  += estimasi;

            cout << setw(22) << left << daftarDokter[i].nama
                 << setw(12) << jumlahPasien
                 << "Rp " << estimasi << "\n";

        }
        garis(65);
        cout << setw(34) << left << "TOTAL ESTIMASI PENDAPATAN" << "Rp " << grandTotal << "\n";
        cout << "Terbilang : " << terbilang(grandTotal) << "\n";
        garis(65);

    }

    void laporanGabunganMedisDanKeuangan(Dokter& dok, RiwayatMedis& riwayat, SistemPelayananUmum& spu, SistemLaboratorium& slab, Obat& obat) {

        clearScreen();
        garis(55);
        cout << "   LAPORAN GABUNGAN MEDIS & KEUANGAN\n";
        garis(55);
        estimasiPendapatanPerDokter(dok, riwayat);
        rekapPerKategori(spu, slab, obat);

    }

    void menu(SistemPelayananUmum& spu, SistemLaboratorium& slab, Obat& obat, SistemKasir& kasir, Dokter& dok, RiwayatMedis& riwayat) {

        int pilihan;

        do {
            cout << "\n=== MENU LAPORAN KEUANGAN ===\n"
                 << "1. Rekap per Kategori\n"
                 << "2. Grafik Pemasukan\n"
                 << "3. Laporan Lengkap\n"
                 << "4. Estimasi Pendapatan per Dokter\n"
                 << "5. Laporan Gabungan Medis & Keuangan\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: rekapPerKategori(spu, slab, obat);                              break;
                case 2: grafikPemasukan(spu, slab, obat);                               break;
                case 3: laporanLengkap(spu, slab, obat, kasir);                         break;
                case 4: estimasiPendapatanPerDokter(dok, riwayat);                       break;
                case 5: laporanGabunganMedisDanKeuangan(dok, riwayat, spu, slab, obat);  break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        }
		while (pilihan != 0);

    }

};


// ============================================================
//  VALIDASI INPUT & SIMPAN/MUAT DATA KE FILE
// ============================================================


bool validasiAngka(const string& input) {
    if (input.empty()) return false;
    for (size_t i = 0; i < input.length(); i++) {
        if (!isdigit(input[i])) return false;

    }
    return true;

}

bool validasiTanggal(const string& tgl) {
    if (tgl.length() != 10) return false;
    if (tgl[2] != '/' || tgl[5] != '/') return false;
    for (int i = 0; i < (int)tgl.length(); i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(tgl[i])) return false;

    }
    return true;

}

bool validasiJenisKelamin(char jk) {
    return (jk == 'L' || jk == 'l' || jk == 'P' || jk == 'p');

}

bool validasiTeksTidakKosong(const string& teks) {
    return !teks.empty();

}

bool validasiGolonganDarah(const string& gol) {
    string valid[8] = {"A", "B", "AB", "O", "A+", "A-", "B+", "B-"};
    for (int i = 0; i < 8; i++)
        if (gol == valid[i]) return true;
    return false;

}

bool validasiNomorTelepon(const string& no) {
    if (no.length() < 8 || no.length() > 14) return false;
    for (size_t i = 0; i < no.length(); i++)
        if (!isdigit(no[i]) && no[i] != '+') return false;
    return true;

}

class SimpanData {

public:

    void simpanDataPasienKeFile(SistemPasien& sp, const string& namaFile) {

        ofstream file(namaFile.c_str());
        if (!file.is_open()) { cout << "Gagal membuka file untuk menyimpan!\n"; return; }

        DataPasien* daftar = sp.getDaftar();
        int jml = sp.getJumlah();
        file << jml << "\n";
        for (int i = 0; i < jml; i++) {
            file << daftar[i].id            << "|"
                 << daftar[i].nama           << "|"
                 << daftar[i].jenisKelamin   << "|"
                 << daftar[i].tanggalLahir   << "|"
                 << daftar[i].umur           << "|"
                 << daftar[i].golonganDarah  << "|"
                 << daftar[i].alamat         << "\n";

        }
        file.close();
        cout << "Data pasien berhasil disimpan ke file '" << namaFile << "'.\n";

    }

    void muatDataPasienDariFile(const string& namaFile) {

        ifstream file(namaFile.c_str());
        if (!file.is_open()) { cout << "File '" << namaFile << "' tidak ditemukan!\n"; return; }

        int jml;
        file >> jml;
        file.ignore();
        cout << "\n--- Pratinjau Data dari File '" << namaFile << "' ---\n";
        garis(60);
        for (int i = 0; i < jml; i++) {
            string baris;
            if (!getline(file, baris)) break;
            int kolom = 0;
            string potongan = "";
            cout << (i + 1) << ". ";
            for (size_t c = 0; c < baris.length(); c++) {
                if (baris[c] == '|') {
                    cout << potongan << " | ";
                    potongan = "";
                    kolom++;
                } else {
                    potongan += baris[c];

                }

            }
            cout << potongan << "\n";

        }

        garis(60);
        file.close();
        cout << "Pratinjau selesai. Data di atas belum otomatis dimasukkan ke memori,\n"
             << "gunakan menu Tambah Pasien jika ingin memasukkannya kembali secara manual.\n";
    }

    void simpanLaporanKeuanganKeFile(SistemPelayananUmum& spu, SistemLaboratorium& slab, const string& namaFile) {

        ofstream file(namaFile.c_str());
        if (!file.is_open()) { cout << "Gagal membuka file laporan!\n"; return; }

        int totalLayanan = spu.getTotalPemasukan();
        int totalLab     = slab.getTotalPemasukan();
        int grandTotal   = totalLayanan + totalLab;

        file << "LAPORAN KEUANGAN RSUD YOGYAKARTA\n";
        file << "================================\n";
        file << "Layanan Umum : Rp " << totalLayanan << "\n";
        file << "Laboratorium : Rp " << totalLab     << "\n";
        file << "Grand Total  : Rp " << grandTotal   << "\n";
        file << "Terbilang    : " << terbilang(grandTotal) << "\n";
        file.close();
        cout << "Laporan keuangan berhasil disimpan ke file '" << namaFile << "'.\n";

    }

    void backupSemuaData(SistemPasien& sp) {

        cout << "\n--- Backup Seluruh Data ---\n";
        simpanDataPasienKeFile(sp, "backup_pasien.txt");
        cout << "Backup data pasien selesai. Pastikan menyimpan modul lain secara berkala.\n";

    }

    void tampilkanPanduanValidasi() {

        cout << "\n--- Panduan Validasi Input ---\n";
        cout << "1. ID/Umur harus berupa angka      -> validasiAngka()\n";
        cout << "2. Tanggal harus dd/mm/yyyy         -> validasiTanggal()\n";
        cout << "3. Jenis kelamin hanya L atau P     -> validasiJenisKelamin()\n";
        cout << "4. Nama dan alamat tidak boleh kosong -> validasiTeksTidakKosong()\n";
        cout << "5. Golongan darah harus valid (A/B/AB/O, +/-) -> validasiGolonganDarah()\n";
        cout << "6. Nomor telepon hanya boleh angka dan tanda '+' -> validasiNomorTelepon()\n";

    }

    void menu(SistemPasien& sp, SistemPelayananUmum& spu, SistemLaboratorium& slab) {

        int pilihan;

        do {
            cout << "\n=== MENU VALIDASI & PENYIMPANAN DATA ===\n"
                 << "1. Simpan Data Pasien ke File\n"
                 << "2. Muat / Pratinjau Data Pasien dari File\n"
                 << "3. Simpan Laporan Keuangan ke File\n"
                 << "4. Backup Semua Data\n"
                 << "5. Panduan Validasi Input\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: simpanDataPasienKeFile(sp, "data_pasien.txt");          break;
                case 2: muatDataPasienDariFile("data_pasien.txt");              break;
                case 3: simpanLaporanKeuanganKeFile(spu, slab, "laporan.txt");  break;
                case 4: backupSemuaData(sp);                                    break;
                case 5: tampilkanPanduanValidasi();                            break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        }
		while (pilihan != 0);

    }

};


// ============================================================
//  CLASS: KartuBerobat
// ============================================================


struct DataKartu {

    string idPasien;
    string namaPasien;
    string idDokterTetap;
    string namaDokterTetap;
    string nomorKartu;
    string tanggalCetak;

};

class KartuBerobat {

private:

    DataKartu daftar[100];
    int jumlah;
    int noUrutKartu;

    void cetakBingkaiAtas() {
        cout << "+----------------------------------------+\n";

    }

    void cetakBingkaiBawah() {
        cout << "+----------------------------------------+\n";

    }

public:

    KartuBerobat() { jumlah = 0; noUrutKartu = 0; }

    string buatNomorKartu() {
        noUrutKartu++;
        string nomor = "KRT" + intToStr(noUrutKartu);
        while (nomor.length() < 7) nomor = "KRT0" + nomor.substr(3);
        return nomor;

    }

    void cetakKartuBaru(SistemPasien& sp, Dokter& dok) {

        if (jumlah >= 100) { cout << "Kapasitas kartu penuh!\n"; return; }
        string idPasien;
        cout << "ID Pasien      : "; cin >> idPasien;
        DataPasien* p = sp.cariPasien(idPasien);
        if (p == NULL) { cout << "Pasien tidak ditemukan!\n"; return; }

        string idDokter;
        cout << "ID Dokter Tetap: "; cin >> idDokter;
        DataDokter* d = dok.cariDokter(idDokter);
        if (d == NULL) { cout << "Dokter tidak ditemukan!\n"; return; }

        DataKartu k;
        k.idPasien        = idPasien;
        k.namaPasien       = p->nama;
        k.idDokterTetap    = idDokter;
        k.namaDokterTetap  = d->nama;
        k.nomorKartu       = buatNomorKartu();

        cin.ignore();
        cout << "Tanggal Cetak (dd/mm/yyyy): "; getline(cin, k.tanggalCetak);

        daftar[jumlah] = k;
        jumlah++;

        clearScreen();

        cout << "\n";
        cetakBingkaiAtas();
        cout << "|        KARTU BEROBAT RSUD YOGYAKARTA    |\n";
        cetakBingkaiBawah();
        cout << "No. Kartu   : " << k.nomorKartu        << "\n";
        cout << "ID Pasien   : " << k.idPasien           << "\n";
        cout << "Nama        : " << k.namaPasien         << "\n";
        cout << "Jenis Kel.  : " << p->jenisKelamin       << "\n";
        cout << "Tgl Lahir   : " << p->tanggalLahir        << "\n";
        cout << "Gol. Darah  : " << p->golonganDarah        << "\n";
        cout << "Dokter Tetap: " << k.namaDokterTetap          << "\n";
        cout << "Dicetak     : " << k.tanggalCetak              << "\n";

        cetakBingkaiAtas();

        cout << "  Mohon bawa kartu ini setiap berobat\n";
        cetakBingkaiBawah();

    }

    void cetakUlangKartu() {

        string nomor;

        cout << "Masukkan Nomor Kartu: "; cin >> nomor;
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].nomorKartu == nomor) {
                cetakBingkaiAtas();
                cout << "|       KARTU BEROBAT (CETAK ULANG)       |\n";
                cetakBingkaiBawah();
                cout << "No. Kartu   : " << daftar[i].nomorKartu      << "\n";
                cout << "ID Pasien   : " << daftar[i].idPasien        << "\n";
                cout << "Nama        : " << daftar[i].namaPasien      << "\n";
                cout << "Dokter Tetap: " << daftar[i].namaDokterTetap << "\n";
                cetakBingkaiAtas();
                return;

            }

        }
        cout << "Nomor kartu tidak ditemukan.\n";

    }

    void daftarKartuTercetak() {

        garis(75);
        cout << setw(10) << left << "No.Kartu"
             << setw(12) << "ID Pasien"
             << setw(22) << "Nama Pasien"
             << "Dokter Tetap\n";
        garis(75);

        for (int i = 0; i < jumlah; i++) {
            cout << setw(10) << daftar[i].nomorKartu
                 << setw(12) << daftar[i].idPasien
                 << setw(22) << daftar[i].namaPasien
                 << daftar[i].namaDokterTetap << "\n";

        }
        if (jumlah == 0) cout << "(Belum ada kartu yang tercetak)\n";
        garis(75);

    }

    void cariKartuByPasien() {

        string idPasien;

        cout << "ID Pasien: "; cin >> idPasien;
        bool ada = false;
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idPasien == idPasien) {
                cout << "Nomor Kartu: " << daftar[i].nomorKartu
                     << " (Dokter Tetap: " << daftar[i].namaDokterTetap << ")\n";
                ada = true;

            }

        }
        if (!ada) cout << "Pasien ini belum memiliki kartu berobat.\n";

    }

    void menu(SistemPasien& sp, Dokter& dok) {

        int pilihan;

        do {
            cout << "\n=== MENU KARTU BEROBAT ===\n"
                 << "1. Cetak Kartu Baru\n"
                 << "2. Cetak Ulang Kartu\n"
                 << "3. Daftar Kartu Tercetak\n"
                 << "4. Cari Kartu per Pasien\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: cetakKartuBaru(sp, dok);  break;
                case 2: cetakUlangKartu();        break;
                case 3: daftarKartuTercetak();    break;
                case 4: cariKartuByPasien();      break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        }
		while (pilihan != 0);

    }
    int getJumlah() const { return jumlah; }

};


// ============================================================
//  CLASS: JadwalOperasi
// ============================================================


struct DataOperasi {

    string idPasien;
    string namaPasien;
    string jenisOperasi;
    string idDokter;
    string namaDokter;
    string tanggalOperasi;
    string ruangOperasi;
    string status;     // Terjadwal, Berlangsung, Selesai, Dibatalkan

};

class JadwalOperasi {

private:

    DataOperasi daftar[80];
    int jumlah;

public:

    JadwalOperasi() { jumlah = 0; }

    void tambahJadwal(SistemPasien& sp, Dokter& dok) {

        if (jumlah >= 80) { cout << "Jadwal operasi penuh!\n"; return; }
        DataOperasi o;

        cout << "\n--- Tambah Jadwal Operasi ---\n";
        cout << "ID Pasien      : "; cin >> o.idPasien;
        DataPasien* p = sp.cariPasien(o.idPasien);
        if (p == NULL) { cout << "Pasien tidak ditemukan!\n"; return; }
        o.namaPasien = p->nama;

        cout << "ID Dokter Bedah: "; cin >> o.idDokter;
        DataDokter* d = dok.cariDokter(o.idDokter);
        if (d == NULL) { cout << "Dokter tidak ditemukan!\n"; return; }
        o.namaDokter = d->nama;

        cin.ignore();
        cout << "Jenis Operasi        : "; getline(cin, o.jenisOperasi);
        cout << "Tanggal (dd/mm/yyyy) : "; getline(cin, o.tanggalOperasi);
        cout << "Ruang Operasi        : "; getline(cin, o.ruangOperasi);
        o.status = "Terjadwal";

        daftar[jumlah] = o;
        jumlah++;
        cout << "Jadwal operasi berhasil ditambahkan!\n";

    }

    void tampilJadwal() {

        garis(85);
        cout << setw(20) << left << "Pasien"
             << setw(18) << "Jenis Operasi"
             << setw(18) << "Dokter Bedah"
             << setw(12) << "Tanggal"
             << "Status\n";
        garis(85);

        for (int i = 0; i < jumlah; i++) {
            cout << setw(20) << daftar[i].namaPasien
                 << setw(18) << daftar[i].jenisOperasi
                 << setw(18) << daftar[i].namaDokter
                 << setw(12) << daftar[i].tanggalOperasi
                 << daftar[i].status << "\n";

        }
        if (jumlah == 0) cout << "(Belum ada jadwal operasi)\n";
        garis(85);

    }

    void updateStatusOperasi() {

        string idPasien;
        cout << "ID Pasien      : "; cin >> idPasien;
        cout << "Jenis Operasi  : ";
        string jenis; cin.ignore(); getline(cin, jenis);

        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idPasien == idPasien && daftar[i].jenisOperasi == jenis) {
                cout << "Status Baru (Terjadwal/Berlangsung/Selesai/Dibatalkan): ";
                getline(cin, daftar[i].status);
                cout << "Status operasi berhasil diperbarui.\n";
                return;

            }

        }
        cout << "Jadwal operasi tidak ditemukan.\n";

    }

    void batalkanOperasi() {

        string idPasien;
        cout << "ID Pasien     : "; cin >> idPasien;
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idPasien == idPasien && daftar[i].status != "Selesai") {
                daftar[i].status = "Dibatalkan";
                cout << "Jadwal operasi untuk " << daftar[i].namaPasien << " telah dibatalkan.\n";
                return;

            }

        }
        cout << "Jadwal operasi tidak ditemukan atau sudah selesai.\n";

    }

    void jadwalPerRuang() {

        string ruang;
        cout << "Nama Ruang Operasi: "; cin >> ruang;
        bool ada = false;
        garis(50);
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].ruangOperasi == ruang) {
                cout << "- " << daftar[i].namaPasien << " (" << daftar[i].tanggalOperasi
                     << ") status: " << daftar[i].status << "\n";
                ada = true;

            }

        }
        if (!ada) cout << "Tidak ada jadwal untuk ruang " << ruang << ".\n";
        garis(50);

    }

    void menu(SistemPasien& sp, Dokter& dok) {

        int pilihan;

        do {
            cout << "\n=== MENU JADWAL OPERASI ===\n"
                 << "1. Tambah Jadwal Operasi\n"
                 << "2. Tampilkan Semua Jadwal\n"
                 << "3. Update Status Operasi\n"
                 << "4. Batalkan Jadwal Operasi\n"
                 << "5. Jadwal per Ruang Operasi\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: tambahJadwal(sp, dok);     break;
                case 2: tampilJadwal();            break;
                case 3: updateStatusOperasi();     break;
                case 4: batalkanOperasi();         break;
                case 5: jadwalPerRuang();          break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        }
		while (pilihan != 0);

    }
    int getJumlah() const { return jumlah; }

};


// ============================================================
//  CLASS: Notifikasi (Pengingat Tagihan)
// ============================================================


class Notifikasi {

public:

    void tagihanBelumLunasLayanan(SistemPasien& sp, SistemPelayananUmum& spu) {

        DataLayanan* daftar = spu.getDaftar();
        int jml = spu.getJumlah();
        bool ada = false;

        garis(60);
        cout << "PENGINGAT TAGIHAN - LAYANAN UMUM\n";
        garis(60);
        for (int i = 0; i < jml; i++) {
            if (!daftar[i].sudahBayar) {
                cout << "- " << daftar[i].nama << " (ID: " << daftar[i].idPasien
                     << ") belum bayar Rp " << daftar[i].biaya << "\n";
                ada = true;

            }

        }
        if (!ada) cout << "Semua tagihan layanan umum sudah lunas.\n";
        garis(60);

    }

    void tagihanBelumLunasLab(SistemLaboratorium& slab) {

        DataLab* daftar = slab.getDaftar();
        int jml = slab.getJumlah();
        bool ada = false;

        garis(60);
        cout << "PENGINGAT TAGIHAN - LABORATORIUM\n";
        garis(60);
        for (int i = 0; i < jml; i++) {
            if (!daftar[i].sudahBayar) {
                cout << "- " << daftar[i].namaPasien << " (ID: " << daftar[i].idPasien
                     << ") belum bayar Rp " << daftar[i].biaya << " (" << daftar[i].jenisLab << ")\n";
                ada = true;

            }

        }
        if (!ada) cout << "Semua tagihan laboratorium sudah lunas.\n";
        garis(60);

    }

    void ringkasanTotalTertunda(SistemPelayananUmum& spu, SistemLaboratorium& slab) {

        DataLayanan* daftarLayanan = spu.getDaftar();
        int totalTunggakLayanan = 0;
        for (int i = 0; i < spu.getJumlah(); i++)
            if (!daftarLayanan[i].sudahBayar) totalTunggakLayanan += daftarLayanan[i].biaya;

        DataLab* daftarLab = slab.getDaftar();
        int totalTunggakLab = 0;
        for (int i = 0; i < slab.getJumlah(); i++)
            if (!daftarLab[i].sudahBayar) totalTunggakLab += daftarLab[i].biaya;

        int totalTunggak = totalTunggakLayanan + totalTunggakLab;

        cout << "\n--- Ringkasan Total Tunggakan ---\n";
        cout << "Layanan Umum : Rp " << totalTunggakLayanan << "\n";
        cout << "Laboratorium : Rp " << totalTunggakLab     << "\n";
        cout << "TOTAL        : Rp " << totalTunggak        << "\n";
        cout << "Terbilang    : " << terbilang(totalTunggak) << "\n";

    }

    void menu(SistemPasien& sp, SistemPelayananUmum& spu, SistemLaboratorium& slab) {

        int pilihan;

        do {
            cout << "\n=== MENU NOTIFIKASI TAGIHAN ===\n"
                 << "1. Tagihan Belum Lunas - Layanan Umum\n"
                 << "2. Tagihan Belum Lunas - Laboratorium\n"
                 << "3. Ringkasan Total Tunggakan\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: tagihanBelumLunasLayanan(sp, spu); break;
                case 2: tagihanBelumLunasLab(slab);        break;
                case 3: ringkasanTotalTertunda(spu, slab); break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        }
		while (pilihan != 0);

    }

};


// ============================================================
//  CLASS: StatistikPasien
// ============================================================


class StatistikPasien {

public:

    void hitungPerGolonganDarah(SistemPasien& sp) {

        DataPasien* daftar = sp.getDaftar();
        int jml = sp.getJumlah();
        string golongan[8] = {"A", "B", "AB", "O", "A+", "A-", "B+", "B-"};
        int jumlahGol[8] = {0,0,0,0,0,0,0,0};

        for (int i = 0; i < jml; i++) {
            for (int g = 0; g < 8; g++) {
                if (daftar[i].golonganDarah == golongan[g]) {
                    jumlahGol[g]++;
                    break;

                }

            }

        }

        garis(40);
        cout << "STATISTIK GOLONGAN DARAH PASIEN\n";
        garis(40);
        for (int g = 0; g < 8; g++) {
            if (jumlahGol[g] > 0)
                cout << setw(6) << left << golongan[g] << ": " << jumlahGol[g] << " pasien\n";

        }
        garis(40);

    }

    void hitungPerJenisKelamin(SistemPasien& sp) {

        DataPasien* daftar = sp.getDaftar();
        int jml = sp.getJumlah();
        int jumlahL = 0, jumlahP = 0;

        for (int i = 0; i < jml; i++) {
            if (daftar[i].jenisKelamin == 'L' || daftar[i].jenisKelamin == 'l') jumlahL++;
            else if (daftar[i].jenisKelamin == 'P' || daftar[i].jenisKelamin == 'p') jumlahP++;

        }

        cout << "\n--- Statistik Jenis Kelamin ---\n";
        cout << "Laki-laki : " << jumlahL << " pasien\n";
        cout << "Perempuan : " << jumlahP << " pasien\n";
        cout << "Total     : " << jml << " pasien\n";

    }

    void hitungRataRataUmur(SistemPasien& sp) {

        DataPasien* daftar = sp.getDaftar();
        int jml = sp.getJumlah();
        if (jml == 0) { cout << "Belum ada data pasien.\n"; return; }

        int totalUmur = 0;

        for (int i = 0; i < jml; i++) totalUmur += daftar[i].umur;
        double rata = (double)totalUmur / jml;

        cout << "\n--- Rata-rata Umur Pasien ---\n";
        cout << fixed << setprecision(1);
        cout << "Rata-rata umur: " << rata << " tahun (dari " << jml << " pasien)\n";
        cout.unsetf(ios::fixed);

    }

    void pasienTermudaTertua(SistemPasien& sp) {

        DataPasien* daftar = sp.getDaftar();
        int jml = sp.getJumlah();
        if (jml == 0) { cout << "Belum ada data pasien.\n"; return; }

        int idxTermuda = 0, idxTertua = 0;
        for (int i = 1; i < jml; i++) {
            if (daftar[i].umur < daftar[idxTermuda].umur) idxTermuda = i;
            if (daftar[i].umur > daftar[idxTertua].umur)  idxTertua  = i;

        }

        cout << "\n--- Pasien Termuda & Tertua ---\n";
        cout << "Termuda : " << daftar[idxTermuda].nama << " (" << daftar[idxTermuda].umur << " tahun)\n";
        cout << "Tertua  : " << daftar[idxTertua].nama  << " (" << daftar[idxTertua].umur  << " tahun)\n";

    }

    void laporanStatistikLengkap(SistemPasien& sp) {

        clearScreen();
        garis(45);
        cout << "      LAPORAN STATISTIK PASIEN\n";
        garis(45);
        hitungPerGolonganDarah(sp);
        hitungPerJenisKelamin(sp);
        hitungRataRataUmur(sp);
        pasienTermudaTertua(sp);

    }

    void menu(SistemPasien& sp) {

        int pilihan;

        do {
            cout << "\n=== MENU STATISTIK PASIEN ===\n"
                 << "1. Statistik Golongan Darah\n"
                 << "2. Statistik Jenis Kelamin\n"
                 << "3. Rata-rata Umur Pasien\n"
                 << "4. Pasien Termuda & Tertua\n"
                 << "5. Laporan Statistik Lengkap\n"
                 << "0. Kembali\n"
                 << "Pilih: ";
            cin >> pilihan;

            clearScreen();

            switch (pilihan) {
                case 1: hitungPerGolonganDarah(sp);    break;
                case 2: hitungPerJenisKelamin(sp);     break;
                case 3: hitungRataRataUmur(sp);        break;
                case 4: pasienTermudaTertua(sp);       break;
                case 5: laporanStatistikLengkap(sp);   break;
                case 0: break;
                default: cout << "Pilihan salah!\n";

            }

        }
		while (pilihan != 0);

    }

};


// ============================================================
//  EXTENSION 1: Manajemen Inventori Alat Medis
// ============================================================


struct DataInventori {

    string idAlat;
    string namaAlat;
    int stok;
    string kondisi; // Baik, Rusak, Maintenance
    string tanggalUpdate;

};

class InventoriMedis {

private:

    DataInventori daftar[150];
    int jumlah;

public:

    InventoriMedis() {
        jumlah = 0;
        // Seed data
        daftar[0].idAlat = "ALT001"; daftar[0].namaAlat = "Stetoskop"; daftar[0].stok = 25; daftar[0].kondisi = "Baik"; daftar[0].tanggalUpdate = "01/07/2026";
        jumlah = 1;

    }

    void tambahAlat() {

        if (jumlah >= 150) { cout << "Inventori penuh!\n"; return; }
        DataInventori a;
        cout << "ID Alat: "; cin >> a.idAlat;
        cin.ignore();
        cout << "Nama Alat: "; getline(cin, a.namaAlat);
        cout << "Stok: "; cin >> a.stok;
        cin.ignore();
        cout << "Kondisi (Baik/Rusak/Maintenance): "; getline(cin, a.kondisi);
        cout << "Tanggal Update: "; getline(cin, a.tanggalUpdate);
        daftar[jumlah] = a;
        jumlah++;
        cout << "Alat medis berhasil ditambahkan.\n";

    }

    void tampilInventori() {

        garis(70);
        cout << setw(10) << "ID" << setw(25) << "Nama Alat" << setw(8) << "Stok" << setw(15) << "Kondisi" << "Update\n";
        garis(70);
        for (int i = 0; i < jumlah; i++) {
            cout << setw(10) << daftar[i].idAlat << setw(25) << daftar[i].namaAlat << setw(8) << daftar[i].stok 
                 << setw(15) << daftar[i].kondisi << daftar[i].tanggalUpdate << "\n";

        }
        garis(70);

    }

    void updateStok() {

        string id;
        cout << "ID Alat: "; cin >> id;
        for (int i = 0; i < jumlah; i++) {
            if (daftar[i].idAlat == id) {
                int delta;
                cout << "Tambah/Kurangi Stok: "; cin >> delta;
                daftar[i].stok += delta;
                cout << "Stok diperbarui.\n";
                return;

            }

        }
        cout << "Alat tidak ditemukan.\n";

    }

    void menu() {

        int p;

        do {
            cout << "\n=== MENU INVENTORI MEDIS ===\n1. Tambah Alat\n2. Tampil Inventori\n3. Update Stok\n0. Kembali\nPilih: ";
            cin >> p;
            clearScreen();
            if (p == 1) tambahAlat();
            else if (p == 2) tampilInventori();
            else if (p == 3) updateStok();

        }
		while (p != 0);

    }

};


// ============================================================
//  EXTENSION 2: Manajemen Staff Rumah Sakit
// ============================================================


struct DataStaff {

    string idStaff;
    string nama;
    string jabatan;
    string departemen;
    int gajiBulanan;

};

class ManajemenStaff {

private:

    DataStaff daftar[200];
    int jumlah;

public:

    ManajemenStaff() { jumlah = 0; }

    void tambahStaff() {
        if (jumlah >= 200) return;
        DataStaff s;
        cout << "ID Staff: "; cin >> s.idStaff;
        cin.ignore();
        cout << "Nama: "; getline(cin, s.nama);
        cout << "Jabatan: "; getline(cin, s.jabatan);
        cout << "Departemen: "; getline(cin, s.departemen);
        cout << "Gaji Bulanan: "; cin >> s.gajiBulanan;
        daftar[jumlah++] = s;
        cout << "Staff ditambahkan.\n";

    }

    void tampilStaff() {

        garis();
        for (int i = 0; i < jumlah; i++) {
            cout << daftar[i].idStaff << " - " << daftar[i].nama << " (" << daftar[i].jabatan << ")\n";

        }
        garis();

    }

    void menu() {

        int pilihan;

        do {
            cout << "\n=== MENU MANAJEMEN STAFF ===\n1. Tambah Staff\n2. Daftar Staff\n0. Kembali\nPilih: ";
            cin >> pilihan;

            clearScreen();

            if (pilihan == 1) tambahStaff();
            else if (pilihan == 2) tampilStaff();

        }
		while (pilihan != 0);

    }

};


// ============================================================
//  EXTENSION 3: Sistem Appointment Dokter
// ============================================================


struct DataAppointment {

    string idPasien;
    string namaPasien;
    string idDokter;
    string tanggal;
    string jam;
    string status;

};

class SistemAppointment {

private:

    DataAppointment daftar[300];
    int jumlah;

public:

    SistemAppointment() { jumlah = 0; }

    void buatAppointment(SistemPasien& sp, Dokter& dok) {

        if (jumlah >= 300) return;
        DataAppointment ap;
        cout << "ID Pasien: "; cin >> ap.idPasien;
        DataPasien* p = sp.cariPasien(ap.idPasien);
        if (!p) return;
        ap.namaPasien = p->nama;

        cout << "ID Dokter: "; cin >> ap.idDokter;
        if (!dok.cariDokter(ap.idDokter)) return;

        cin.ignore();
        cout << "Tanggal: "; getline(cin, ap.tanggal);
        cout << "Jam: "; getline(cin, ap.jam);
        ap.status = "Terjadwal";

        daftar[jumlah++] = ap;
        cout << "Appointment dibuat.\n";

    }

    void tampilAppointment() {

        garis(60);
        for (int i = 0; i < jumlah; i++) {
            cout << daftar[i].namaPasien << " dengan dokter ID " << daftar[i].idDokter << " pada " << daftar[i].tanggal << " " << daftar[i].jam << "\n";
        }
        garis(60);
    }

    void menu(SistemPasien& sp, Dokter& dok) {

        int p;
        do {
            cout << "\n=== MENU APPOINTMENT ===\n1. Buat Appointment\n2. Tampil Semua\n0. Kembali\nPilih: ";
            cin >> p;
            clearScreen();
            if (p == 1) buatAppointment(sp, dok);
            else if (p == 2) tampilAppointment();
        } while (p != 0);
    }
};

// ============================================================
//  EXTENSION 4: Manajemen Farmasi Lanjutan
// ============================================================
class FarmasiLanjutan {

public:

    void cekExpired(Obat& obat) {
        cout << "\n--- Cek Obat Expired (simulasi) ---\n";
        cout << "Tidak ada obat expired saat ini.\n";
    }

    void restockOtomatis(Obat& obat) {
        cout << "Restock otomatis dilakukan untuk obat dengan stok rendah.\n";
    }

    void menu(Obat& obat) {
        int p;
        do {
            cout << "\n=== MENU FARMASI LANJUTAN ===\n1. Cek Expired\n2. Restock Otomatis\n0. Kembali\nPilih: ";
            cin >> p;
            clearScreen();
            if (p == 1) cekExpired(obat);
            else if (p == 2) restockOtomatis(obat);
        } while (p != 0);
    }
};

// ============================================================
//  EXTENSION 5: Sistem Audit Log
// ============================================================

class AuditLog {

private:
    string log[500];
    int count;

public:
    AuditLog() { count = 0; }

    void tambahLog(const string& aksi) {
        if (count < 500) {
            log[count++] = aksi + " - " + "Waktu: " + "07/08/2026";
        }
    }

    void tampilLog() {
        garis(50);
        for (int i = 0; i < count; i++) {
            cout << log[i] << "\n";
        }
        garis(50);
    }

    void menu() {
        int p;
        do {
            cout << "\n=== MENU AUDIT LOG ===\n1. Tampil Log\n0. Kembali\nPilih: ";
            cin >> p;
            clearScreen();
            if (p == 1) tampilLog();
        } while (p != 0);
    }
};

// ============================================================
//  LOGIN ADMIN (diperluas)
// ============================================================

bool loginAdmin() {
    string user = "admin";
    string pass = "rs123";
    string u, p;
    cout << "\n============================\n";
    cout << "   LOGIN SISTEM RUMAH SAKIT \n";
    cout << "============================\n";
    cout << "Username : "; cin >> u;
    cout << "Password : "; cin >> p;
    if (u == user && p == pass) {
        cout << "Login berhasil! Selamat datang.\n";
        return true;
    }
    cout << "Username atau password salah!\n";
    return false;
}

// ============================================================
//  MAIN (diperluas dengan modul baru)
// ============================================================

int main() {
    int coba = 0;
    while (coba < 3) {
        if (loginAdmin()) break;
        coba++;
        if (coba == 3) {
            cout << "Terlalu banyak percobaan. Program ditutup.\n";
            return 1;
        }
    }

    SistemPasien        sp;
    SistemPelayananUmum spu;
    SistemLaboratorium  slab;
    Obat                obat;
    SistemKasir         kasir;
    Dokter              dokter;
    RiwayatMedis        riwayat;
    Kamar               kamar;
    Antrian             antrian;
    LaporanKeuangan     laporan;
    SimpanData          simpan;
    KartuBerobat        kartu;
    JadwalOperasi       jadwalOp;
    Notifikasi          notifikasi;
    StatistikPasien     statistik;

    // Modul tambahan

    InventoriMedis      inventori;
    ManajemenStaff      staff;
    SistemAppointment   appointment;
    FarmasiLanjutan     farmasiLanjutan;
    AuditLog            audit;

    int pilihan;
    clearScreen();

    garis(35);
    cout << "   SISTEM INFORMASI RUMAH SAKIT\n";
    garis(35);
    do {
        cout << "1. Sistem Pasien\n"
             << "2. Antrian Pasien\n"
             << "3. Kartu Berobat\n"
             << "4. Statistik Pasien\n"
             << "5. Validasi & Simpan Data Pasien\n"
             << "6. Riwayat Medis\n"
             << "7. Layanan Umum\n"
             << "8. Appointment Dokter\n"
             << "9. Kamar / Rawat Inap\n"
             << "10. Laboratorium\n"
             << "11. Obat\n"
             << "12. Farmasi Lanjutan\n"
             << "13. Inventori Medis\n"
             << "14. Data Dokter\n"
             << "15. Jadwal Operasi\n"
             << "16. Manajemen Staff\n"
             << "17. Kasir\n"
             << "18. Notifikasi Tagihan\n"
             << "19. Laporan Keuangan\n"
             << "20. Audit Log\n"
             << "0. Keluar\n"
             << "Pilih: ";
        cin >> pilihan;

        clearScreen();

        switch (pilihan) {
            case 1:  sp.menu();                                       break;
            case 2:  antrian.menu(sp);                                break;
            case 3:  kartu.menu(sp, dokter);                          break;
            case 4:  statistik.menu(sp);                              break;
            case 5:  simpan.menu(sp, spu, slab);    	              break;
            case 6:  riwayat.menu(sp, dokter);                        break;
            case 7:  spu.menu(sp);			                          break;
            case 8:  appointment.menu(sp, dokter);                    break;
            case 9:  kamar.menu(sp);                                  break;
            case 10: slab.menu(sp);									  break;
            case 11: obat.menu();				                      break;
            case 12: farmasiLanjutan.menu(obat);                      break;
            case 13: inventori.menu();			                      break;
            case 14: dokter.menu();					                  break;
            case 15: jadwalOp.menu(sp, dokter);                       break;
            case 16: staff.menu();                	                  break;
            case 17: kasir.menu(obat, spu, slab, sp);                 break;
            case 18: notifikasi.menu(sp, spu, slab);                  break;
            case 19: laporan.menu(spu, slab, obat, kasir, dokter, riwayat);break;
            case 20: audit.menu();                                    break;
            case 0:  cout << "Terima kasih, sampai jumpa!\n"; break;
            default: cout << "Pilihan salah!\n";
        }
    } while (pilihan != 0);

    return 0;
}
