# 🏥 MEDICAL EMERGENCY
### Kamus Istilah Medis Inggris – Indonesia Berbasis C++ dengan Custom Hash Map

## 📌 Deskripsi Proyek

**Medical Emergency** merupakan aplikasi kamus istilah medis yang dibuat menggunakan bahasa pemrograman C++ dengan bantuan library SDL2 dan Dear ImGui. Aplikasi ini bertujuan untuk membantu pengguna memahami berbagai istilah medis dalam bahasa Inggris beserta terjemahannya ke dalam bahasa Indonesia.

Program ini mendukung pencarian istilah dalam dua arah, yaitu dari bahasa Inggris ke bahasa Indonesia dan sebaliknya. Untuk mengelola dan mencari data, aplikasi menggunakan struktur data **Custom Hash Map** yang dibuat secara mandiri tanpa menggunakan `std::map` maupun `std::unordered_map`.

Selain menampilkan terjemahan, aplikasi ini juga memiliki fitur **Easter Egg** berupa tampilan informasi medis, animasi Electrocardiogram (EKG), visualisasi X-Ray, peringatan stroke, dan simulasi gagal jantung. Fitur tersebut dibuat agar aplikasi tidak hanya berfungsi sebagai kamus, tetapi juga memberikan pengalaman belajar yang lebih menarik.

---

## 🎯 Tujuan Proyek

Tujuan dari pembuatan aplikasi Medical Emergency adalah:

1. Membuat kamus istilah medis yang dapat menerjemahkan istilah dari bahasa Inggris ke bahasa Indonesia dan sebaliknya.
2. Menerapkan struktur data Custom Hash Map dalam proses penyimpanan dan pencarian data.
3. Memahami penerapan fungsi hash dan penanganan tabrakan (*collision handling*).
4. Menerapkan konsep pemrograman berorientasi objek (OOP), khususnya pewarisan dan polimorfisme.
5. Membuat tampilan interaktif menggunakan SDL2 dan Dear ImGui.
6. Menambahkan fitur Easter Egg sebagai informasi dan visualisasi pendukung untuk istilah medis tertentu.

---

## ✨ Fitur Utama

### 1. Kamus Medis Dua Arah
- Pencarian istilah medis dari bahasa Inggris ke bahasa Indonesia.
- Pencarian istilah medis dari bahasa Indonesia ke bahasa Inggris.
- Menampilkan hasil terjemahan berdasarkan kata yang dimasukkan.
- Menampilkan pesan apabila istilah tidak ditemukan.
- Pencarian tidak membedakan penggunaan huruf besar dan huruf kecil.

### 2. Custom Hash Map
Aplikasi menggunakan struktur data Custom Hash Map yang dibuat sendiri untuk menyimpan dan mencari istilah medis.

Beberapa konsep yang diterapkan:

- **Hash Function (djb2):** Mengubah kata menjadi nilai hash untuk menentukan indeks penyimpanan.
- **Separate Chaining:** Menangani tabrakan data dengan menggunakan linked list pada setiap bucket.
- **Collision Handling:** Menangani beberapa data yang memiliki indeks penyimpanan sama.
- **Rehashing:** Menambah kapasitas tabel ketika Load Factor melebihi 0,75.
- **Case Insensitive:** Mengubah kata menjadi huruf kecil sebelum proses pencarian.
- **Load Factor:** Menampilkan perbandingan jumlah data dengan kapasitas tabel.

### 3. Easter Egg dan Visualisasi Medis
Aplikasi memiliki beberapa tampilan khusus yang muncul berdasarkan istilah medis yang dicari, seperti:

- Kartu informasi medis.
- Animasi EKG normal dan tidak beraturan.
- EKG Flatline untuk Cardiac Arrest.
- Peringatan Stroke Alert.
- Visualisasi X-Ray.
- Simulasi perkembangan gagal jantung.

### 4. Hash Map Visualizer
Fitur ini digunakan untuk melihat proses penyimpanan data di dalam Custom Hash Map, meliputi:
- Jumlah data yang tersimpan.
- Kapasitas tabel.
- Nilai Load Factor.
- Pembagian data ke dalam bucket.
- Isi setiap bucket dan hubungan antar-node.

### 5. Tampilan Antarmuka
Aplikasi menggunakan SDL2 dan Dear ImGui untuk membuat antarmuka yang interaktif dan memudahkan pengguna dalam melakukan pencarian istilah medis.

---

## 🩺 Tabel Istilah Medis dan Easter Egg

Berikut adalah daftar 23 istilah medis yang tersedia di dalam aplikasi.

| No. | Istilah Medis | Bahasa Indonesia | Easter Egg yang Ditampilkan | Isi Tampilan |
|---:|---|---|---|---|
| 1 | Insomnia | Insomnia | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 2 | Amnesia | Amnesia | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 3 | Vertigo | Vertigo | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 4 | Cardiac Arrest | Henti Jantung | EKG Flatline | Garis EKG datar + nada panjang "bereeeeeeep" |
| 5 | Placebo | Plasebo | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 6 | Migraine | Migrain | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 7 | Fracture | Patah Tulang | Kartu Informasi Medis | Definisi, gejala, penanganan awal, tanda bahaya |
| 8 | Hemorrhage | Perdarahan | Kartu Informasi Medis | Definisi, gejala, penanganan awal, tanda bahaya |
| 9 | Hypertension | Hipertensi | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 10 | Hypotension | Hipotensi | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 11 | Dehydration | Dehidrasi | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 12 | Seizure | Kejang | Kartu Informasi Medis | Definisi, gejala, penanganan awal, tanda bahaya |
| 13 | Stroke | Stroke | Stroke Alert | Peringatan FAST (Face, Arm, Speech, Time) + monitor & beep |
| 14 | Asthma | Asma | Kartu Informasi Medis | Definisi, gejala, penanganan awal, tanda bahaya |
| 15 | Anemia | Anemia | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 16 | Infection | Infeksi | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 17 | Fever | Demam | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 18 | Fainting | Pingsan | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 19 | Heart Attack | Serangan Jantung | EKG Irregular | Pola EKG tidak teratur + beep monitor |
| 20 | X-Ray | Rontgen | Visualisasi X-Ray | Ilustrasi kerangka dada + siluet jantung |
| 21 | Nausea | Mual | Kartu Informasi Medis | Definisi, gejala umum, penanganan awal |
| 22 | Burn | Luka Bakar | Kartu Informasi Medis | Definisi, gejala, penanganan awal, tanda bahaya |
| 23 | Heart Failure Progression | Simulasi Gagal Jantung | Simulasi Gagal Jantung | EKG + rontgen + BPM + kestabilan + cas defibrilator |

---

## 🧠 Implementasi Struktur Data

### Custom Hash Map

Custom Hash Map merupakan struktur data utama yang digunakan untuk menyimpan pasangan data berupa *key* dan *value*. Pada aplikasi ini, *key* digunakan sebagai istilah medis, sedangkan *value* digunakan untuk menyimpan terjemahannya.

Custom Hash Map dibuat secara mandiri menggunakan beberapa komponen berikut:

| Komponen | Fungsi |
|---|---|
| HashNode | Menyimpan istilah medis, terjemahan, pointer Easter Egg, dan pointer ke node berikutnya. |
| djb2 | Menghasilkan nilai hash dari kata yang dimasukkan. |
| toLower() | Mengubah huruf menjadi huruf kecil sebelum diproses. |
| Separate Chaining | Menangani tabrakan dengan menggunakan linked list. |
| insert() | Menambahkan data baru atau memperbarui data yang sudah tersedia. |
| search() | Mencari istilah medis dan mengambil data yang berhubungan dengannya. |
| rehash() | Memindahkan data ke tabel baru ketika Load Factor melebihi 0,75. |
| nextPrime() | Menentukan kapasitas tabel berikutnya berdasarkan daftar bilangan prima. |
| loadFactor() | Menghitung perbandingan jumlah data dengan kapasitas tabel. |
| clear() | Menghapus node dan membebaskan memori tabel. |

### Penerapan Polimorfisme

Program juga menerapkan konsep polimorfisme melalui kelas dasar `EasterEgg`. Setiap jenis Easter Egg dapat memiliki tampilan yang berbeda, tetapi tetap menggunakan fungsi yang sama, yaitu `renderUI()`.

Dengan cara ini, program dapat menampilkan berbagai jenis visualisasi medis tanpa harus membuat satu fungsi tampilan yang berbeda untuk setiap istilah.

---

## 🛠️ Teknologi yang Digunakan

| Teknologi | Kegunaan |
|---|---|
| C++ | Bahasa pemrograman utama. |
| SDL2 | Membuat jendela aplikasi dan menangani kebutuhan grafis serta input. |
| Dear ImGui | Membuat antarmuka pengguna yang interaktif. |
| Custom Hash Map | Menyimpan dan mencari data istilah medis. |
| Linked List | Menangani tabrakan pada Hash Map melalui Separate Chaining. |
| CMake | Mengatur proses konfigurasi dan build proyek. |
| Ninja | Build system yang digunakan pada proses kompilasi. |

---

## 📁 Struktur Folder Proyek

Berikut gambaran struktur folder utama proyek:

```text
Medical_Emergency/
│
├── include/
│   ├── HashMap.hpp
│   ├── EasterEgg.hpp
│   ├── Gimmicks.hpp
│   └── HeartMonitorSound.hpp
│
├── src/
│   └── main.cpp
│
├── libs/
│   └── imgui/
│
├── CMakeLists.txt
│
├── README.md
│
└── build/
```

**Keterangan file:**

| File | Keterangan |
|---|---|
| `main.cpp` | Program utama yang mengatur tampilan aplikasi, data kamus, proses pencarian, dan pemanggilan Easter Egg. |
| `HashMap.hpp` | Berisi implementasi Custom Hash Map untuk penyimpanan dan pencarian istilah medis. |
| `EasterEgg.hpp` | Berisi kelas dasar Easter Egg sebagai dasar penerapan polimorfisme. |
| `Gimmicks.hpp` | Berisi implementasi berbagai jenis Easter Egg dan visualisasi medis. |
| `HeartMonitorSound.hpp` | Menangani fitur suara pada monitor jantung. |
| `CMakeLists.txt` | Berisi konfigurasi untuk proses build proyek. |
| `libs/imgui/` | Berisi library Dear ImGui yang digunakan dalam antarmuka aplikasi. |

---

## ⚙️ Persyaratan Sistem

Sebelum menjalankan proyek, pastikan perangkat sudah memiliki:

1. Compiler C++ yang mendukung standar C++ yang digunakan proyek.
2. CMake.
3. Ninja Build.
4. Library SDL2.
5. Dear ImGui beserta backend SDL2 yang diperlukan.
6. Git (opsional, untuk mengunduh proyek).

> Catatan: Pastikan konfigurasi dan lokasi library SDL2 sesuai dengan pengaturan yang terdapat di dalam `CMakeLists.txt`.

---

## 🚀 Cara Instalasi dan Menjalankan Program

### 1. Clone Repository

Unduh proyek dari GitHub menggunakan perintah:

```bash
git clone <URL_REPOSITORY>
```

Masuk ke direktori proyek:

```bash
cd Medical_Emergency
```

### 2. Konfigurasi Proyek

Jalankan perintah berikut untuk membuat direktori build menggunakan CMake dan Ninja:

```bash
cmake -S . -B build -G Ninja
```

### 3. Build Program

Setelah konfigurasi selesai, jalankan:

```bash
cmake --build build
```

### 4. Jalankan Aplikasi

Pada Windows, jalankan file executable yang dihasilkan:

```bash
build/kamus.exe
```

> Nama executable dan lokasi hasil build mengikuti konfigurasi pada `CMakeLists.txt`. Jika nama atau lokasi berbeda, sesuaikan perintah di atas.

---

## 📖 Panduan Penggunaan

1. Jalankan aplikasi Medical Emergency.
2. Masukkan istilah medis yang ingin dicari pada kolom pencarian.
3. Pilih arah bahasa pencarian, yaitu Inggris ke Indonesia atau Indonesia ke Inggris.
4. Jalankan proses pencarian.
5. Program akan menampilkan istilah dan terjemahan yang sesuai.
6. Jika istilah memiliki Easter Egg khusus, aplikasi akan menampilkan visualisasi atau informasi yang terhubung dengan istilah tersebut.
7. Jika istilah tidak tersedia, aplikasi akan menampilkan pesan bahwa data tidak ditemukan.
8. Pengguna juga dapat melihat visualisasi penyimpanan data melalui Hash Map Visualizer.

---

## 🔍 Contoh Penggunaan

| Kata yang Dicari | Hasil Terjemahan | Easter Egg |
|---|---|---|
| Insomnia | Insomnia | Kartu Informasi Medis |
| Cardiac Arrest | Henti Jantung | EKG Flatline |
| Stroke | Stroke | Stroke Alert |
| Heart Attack | Serangan Jantung | EKG Irregular |
| X-Ray | Rontgen | Visualisasi X-Ray |
| Heart Failure Progression | Simulasi Gagal Jantung | Simulasi Gagal Jantung |

---

## 📚 Konsep Pemrograman yang Diterapkan

Beberapa konsep pemrograman yang digunakan dalam proyek ini adalah:

- **Object-Oriented Programming (OOP):** Menggunakan class dan object untuk mengatur bagian-bagian program.
- **Encapsulation:** Mengatur akses terhadap data dan fungsi di dalam class.
- **Inheritance:** Menggunakan kelas turunan dari kelas dasar `EasterEgg`.
- **Polymorphism:** Menggunakan fungsi `renderUI()` untuk menampilkan berbagai jenis Easter Egg.
- **Hashing:** Mengubah kata menjadi nilai hash untuk menentukan indeks penyimpanan.
- **Linked List:** Menghubungkan node dalam proses Separate Chaining.
- **Dynamic Memory Allocation:** Menggunakan alokasi dan pembebasan memori secara dinamis.
- **Searching:** Mencari istilah medis berdasarkan key yang dimasukkan pengguna.

---

## ⚠️ Catatan

Aplikasi Medical Emergency dibuat untuk keperluan pembelajaran dan demonstrasi pemrograman. Informasi medis yang ditampilkan merupakan informasi umum dan tidak dimaksudkan untuk menggantikan pemeriksaan, diagnosis, maupun penanganan oleh tenaga medis profesional.

Visualisasi EKG dan simulasi kondisi medis hanya merupakan ilustrasi untuk kebutuhan edukasi, bukan alat pemantauan atau diagnosis medis sungguhan.

---

## 👥 Kelompok 7

**Nama Proyek:** Medical Emergency  
**Mata Kuliah:** Struktur Data  
**Bahasa Pemrograman:** C++  
**Topik:** Kamus Istilah Medis dengan Custom Hash Map dan Easter Egg

### Anggota Kelompok

| No. | NIM | Nama |
|---:|---|---|
| 1 | 11221086 | Andi Firaz Nadhir Baihaqi |
| 2 | 11251092 | Daniel Phillip Limbhoro |
| 3 | 11251094 | Huwaiza Ahmad Azfa |
| 4 | 11251037 | Abdurraham Allif Naufal |
| 5 | 11231051 | Muhammad Arsyad Azzakir |
