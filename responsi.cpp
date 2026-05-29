#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Mahasiswa {
    string nim, nama;
    double tugas, uts, uas, nilaiAkhir;
    char grade;
};

double hitungRekursif(double nilai[], double bobot[], int idx) {
    if (idx < 0) return 0;
    return (nilai[idx] * bobot[idx]) + hitungRekursif(nilai, bobot, idx - 1);
}

int main() {
    Mahasiswa mhs[100];
    int n = 0;
    ifstream inFile("mahasiswa.txt");
    if (!inFile) {
        cout << "File mahasiswa.txt tidak ditemukan!\n";
        return 0;
    }

    while (inFile >> mhs[n].nim >> mhs[n].nama >> mhs[n].tugas >> mhs[n].uts >> mhs[n].uas) {
        n++;
    }
    inFile.close();

    double bobot[3] = {0.3, 0.3, 0.4}; 
    for (int i = 0; i < n; i++) {
        double nilai[3] = {mhs[i].tugas, mhs[i].uts, mhs[i].uas};
        mhs[i].nilaiAkhir = hitungRekursif(nilai, bobot, 2);

        if (mhs[i].nilaiAkhir >= 80) mhs[i].grade = 'A';
        else if (mhs[i].nilaiAkhir >= 70) mhs[i].grade = 'B';
        else if (mhs[i].nilaiAkhir >= 60) mhs[i].grade = 'C';
        else if (mhs[i].nilaiAkhir >= 50) mhs[i].grade = 'D';
        else mhs[i].grade = 'E';
    }

    int pil;
    do {
        cout << "\n=== MENU UTAMA ===\n";
        cout << "1. Cari via NIM\n2. Nilai Terendah\n3. Rata-rata Kelas\n4. Simpan & Keluar\nPilihan: ";
        cin >> pil;

        if (pil == 1) {
            string cari;
            cout << "Masukkan NIM: ";
            cin >> cari;
            bool ketemu = false;
            for (int i = 0; i < n; i++) {
                if (mhs[i].nim == cari) {
                    cout << "Nama: " << mhs[i].nama << "\nNilai Akhir: " << mhs[i].nilaiAkhir << "\nGrade: " << mhs[i].grade << endl;
                    ketemu = true; 
                    break;
                }
            }
            if (!ketemu) cout << "NIM tidak ditemukan.\n";
        } 
        else if (pil == 2) {
            int minIdx = 0;
            for (int i = 1; i < n; i++) {
                if (mhs[i].nilaiAkhir < mhs[minIdx].nilaiAkhir) minIdx = i;
            }
            cout << "Nilai Terendah: " << mhs[minIdx].nama << " (" << mhs[minIdx].nilaiAkhir << ")\n";
        } 
        else if (pil == 3) {
            double total = 0;
            for (int i = 0; i < n; i++) total += mhs[i].nilaiAkhir;
            cout << "Rata-rata Kelas: " << total / n << endl;
        } 
        else if (pil == 4) {
            ofstream outFile("hasil_analisis_nilai.txt");
            outFile << "NIM,Nama,Tugas,UTS,UAS,Akhir,Grade\n";
            double total = 0;
            for (int i = 0; i < n; i++) {
                outFile << mhs[i].nim << "," << mhs[i].nama << "," << mhs[i].tugas << "," 
                        << mhs[i].uts << "," << mhs[i].uas << "," << mhs[i].nilaiAkhir << "," << mhs[i].grade << "\n";
                total += mhs[i].nilaiAkhir;
            }
            outFile << "\nRata-rata: " << total / n << "\n";
            outFile.close();
            cout << "Data berhasil disimpan ke hasil_analisis_nilai.txt\n";
        }
    } while (pil != 4);

    return 0;
}
