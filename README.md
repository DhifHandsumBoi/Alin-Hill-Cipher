# Hill Cipher 2x2 – 5x5 (C++)
**Project Akhir Mata Kuliah Aljabar Linier**

* **Nama:** Dhifan Altaf Safaraz
* **NPM:** 140810250069

---

## Deskripsi Program
Program berbasis Command Line Interface (CLI) yang mengimplementasikan algoritma kriptografi klasik **Hill Cipher** dengan ukuran matriks kunci dinamis $2 \times 2$ hingga $5 \times 5$ dalam aritmetika modulo 26. Seluruh operasi matriks ditulis manual menggunakan tipe data `int` tanpa *library* matriks eksternal.

### Fitur Utama
1. **Ukuran Kunci Otomatis:** Setelah teks dimasukkan, karakter non-huruf dihapus dan huruf diubah ke kapital (`A–Z`). Ukuran matriks kunci $n \times n$ otomatis menyesuaikan panjang teks (1–2 huruf $\rightarrow 2 \times 2$, 3–5 huruf $\rightarrow$ sesuai panjang teks, dan $>5$ huruf $\rightarrow 5 \times 5$).
2. **Enkripsi & Dekripsi dengan Kunci Sementara:** Setiap kali memilih menu enkripsi atau dekripsi, program meminta input matriks kunci tanpa menyimpannya di antara sesi menu.
3. **Validasi Kunci & Panjang Teks:** Menolak input non-angka, mengecek apakah kunci memiliki invers di modulo 26, menambahkan *padding* `X` saat enkripsi jika panjang teks bukan kelipatan $n$, serta langsung menolak dekripsi sebelum input kunci jika panjang teks bukan kelipatan $n$.
4. **Reduksi Modulo Saat Input:** Setiap elemen kunci langsung direduksi dengan `mod26()` saat dibaca agar nilai perhitungan tetap kecil (maksimal $5 \times 25^2 = 3.125$ untuk $n \le 5$) dan aman dari *overflow* pada tipe `int`.

---

## Alur Penggunaan Program
1. Masukkan teks (*plaintext* atau *ciphertext*). Ketik `0` untuk keluar dari program.
2. Program membersihkan teks dan menetapkan ukuran matriks kunci $n \times n$ secara otomatis.
3. Pilih menu:
   * `1. Enkripsi` — masukkan elemen matriks kunci $n \times n$, lalu lihat matriks kunci, determinan mod 26, dan *ciphertext*.
   * `2. Dekripsi` — masukkan elemen matriks kunci $n \times n$ (jika panjang teks kelipatan $n$), lalu lihat matriks kunci, determinan mod 26, dan *plaintext*.
   * `0. Exit` — kembali ke input teks awal.

---

## Penerapan Konsep Aljabar Linier pada Kode

| Konsep Aljabar Linier | Fungsi Terkait | Penjelasan Implementasi |
| :--- | :--- | :--- |
| **Aritmetika Modulo 26 ($\mathbb{Z}_{26}$)** | `mod26()` | Menormalkan bilangan bulat (termasuk negatif) ke rentang `0–25` dengan rumus `((x % 26) + 26) % 26`. |
| **Determinan Matriks ($n \times n$)** | `hitungDeterminanMod26()`, `ambilMinor()` | Menghitung determinan dalam modulo 26 menggunakan ekspansi kofaktor rekursif hingga *base case* $2 \times 2$. |
| **Syarat Keterbalikan (*Invertibility*)** | `cekKunciValid()`, `gcd()` | Memvalidasi matriks kunci agar memenuhi $\det(K) \not\equiv 0 \pmod{26}$ dan $\gcd(\det(K), 26) = 1$ memakai algoritma Euclidean. |
| **Adjoin & Invers Modulo 26** | `hitungInversMatriks()`, `modInverse()` | Mencari *modular multiplicative inverse* determinan, membentuk matriks kofaktor lalu men-*transpose*-nya menjadi adjoin, untuk menghitung $K^{-1} = \det(K)^{-1} \cdot \text{adj}(K) \bmod 26$. |
| **Transformasi Linier (Perkalian Matriks-Vektor)** | `prosesBlok()` | Memecah teks menjadi vektor kolom $n \times 1$ pada $\mathbb{Z}_{26}^n$, lalu mengalikan dengan $K$ untuk enkripsi ($C = KP \bmod 26$) atau $K^{-1}$ untuk dekripsi ($P = K^{-1}C \bmod 26$). |

---

## Cara Menjalankan Program

### Prasyarat
* Compiler C++ (`g++` / MinGW)

### Kompilasi & Eksekusi
1. Buka terminal atau Command Prompt pada direktori project.
2. Compile kode sumber:
   ```bash
   g++ -std=c++17 main.cpp -o hill_cipher
   ```
3. Jalankan program:
   * **Windows:**
     ```bash
     hill_cipher.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./hill_cipher
     ```

---

## Contoh Uji Coba (Input Kunci Satu Baris)

| Ukuran | Contoh Kunci (baris per baris) | $\det \bmod 26$ | Plaintext | Ciphertext |
| :---: | :--- | :---: | :---: | :---: |
| $2 \times 2$ | `3 3 2 5` | `9` | `HI` | `TC` |
| $3 \times 3$ | `1 2 3 0 1 4 5 6 0` | `1` | `CAT` | `HYK` |
| $4 \times 4$ | `3 5 5 5 2 5 2 1 4 1 3 2 5 1 2 3` | `1` | `HALO` | `QYLV` |
| $5 \times 5$ | `1 4 1 3 1 3 1 2 2 5 4 2 4 5 4 5 5 1 1 2 2 5 3 1 5` | `25` | `DUNIA` | `QTOGX` |