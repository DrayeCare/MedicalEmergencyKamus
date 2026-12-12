# Medical Emergency - Kamus Istilah Medis

Aplikasi desktop kamus dua arah English-Indonesia untuk istilah medis. Proyek menggunakan C++11, SDL2, Dear ImGui, dan `CustomHashMap` buatan sendiri.

> Aplikasi ini merupakan media pembelajaran. Informasi dan visualisasi di dalamnya bukan alat diagnosis atau pengganti tenaga medis.

## Fitur
- Pencarian istilah English -> Indonesia dan Indonesia -> English.
- Pencarian tetap menemukan istilah walau arah kamus terbalik (diberi keterangan arah), jadi tidak menampilkan arti yang sama dengan kata yang diketik.
- Hash Map custom: fungsi hash djb2, separate chaining dengan linked list, dan rehash saat load factor > 0,75.
- Pemilihan gimmick per kata juga lewat HashMap (pencarian O(1)), bukan rantai `if-else`.
- Efek suara monitor jantung (procedural via SDL audio, tanpa file audio): beep-beep untuk serangan jantung & stroke, nada panjang "bereeeeeeep" untuk henti jantung.
- Simulasi gagal jantung: mulai dari kondisi **stabil**, tombol **Stabil** / **Kondisi Mengancam** untuk beralih ke flatline, plus tampilan angka **BPM** yang berubah halus (sekitar 70-82) dan suara monitor yang ikut menyesuaikan. Saat kondisi mengancam, EKG tidak langsung flat: tinggi detak turun bertahap dan detak lama tetap terlihat sampai layar menjadi garis lurus. Tombol **Stabil** juga memulihkan secara bertahap: detak baru tumbuh dari garis lurus sampai kembali normal. Monitor EKG ditempatkan berdampingan dengan ilustrasi **rontgen dada** (termasuk siluet jantung) yang berubah **merah** saat kondisi mengancam. Di bawah monitor ada **dua bar**: **Kestabilan Pasien** (0-100%) dan **Cas Defibrilator**. Setelah flatline, cas terisi otomatis dari **0% ke 100% dalam 5 detik**; jantung pasien baru bisa **diklik untuk kejut** saat cas sudah 100%. Kalau cas belum penuh, klik tidak berefek. Setelah kejutan, pasien **bangun kembali** dan bar kestabilan naik bertahap sampai 100%.
- Polimorfisme: gimmick mewarisi `EasterEgg` dan mengimplementasikan `renderUI(SDL_Renderer*)`.
- Visualisasi EKG animasi dengan gelombang P-QRS-T, simulasi flatline lurus untuk kondisi kritis, dan ilustrasi X-ray.
- Easter egg disesuaikan per istilah: kasus jantung memakai monitor EKG, X-ray memakai ilustrasi radiologi, sedangkan istilah non-jantung menampilkan kartu informasi medis (definisi, gejala umum, dan penanganan awal) agar tidak semua kata menampilkan EKG yang sama.
- Visualizer bucket Hash Map untuk melihat isi setiap bucket dan collision chain.

## Persyaratan
- CMake 3.10 atau lebih baru.
- Compiler C++ yang mendukung C++11 (MinGW-w64 atau MSVC).
- SDL2 development package.
- Library Dear ImGui sudah tersedia di `libs/imgui/` (termasuk backend SDL2 dan SDL_Renderer2).

## Cara menjalankan (2 perintah)
Dari folder utama proyek:

```bash
cd "lokasi/folder/proyek"
./run Tugas
```

- PowerShell / Git Bash: `./run Tugas`
- Command Prompt (CMD): `.\run Tugas`

Script `run` otomatis menyiapkan CMake (hanya saat pertama kali), membangun, lalu menjalankan aplikasi. Argumen seperti `Tugas` diteruskan ke aplikasi dan boleh dikosongkan (`./run`). Jika `SDL2.dll` ada di `PATH`, script juga menyalinnya ke folder `build`.

## Build manual (opsional)
Windows + MinGW:

```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
build/kamus.exe
```

Linux:

```bash
cmake -S . -B build
cmake --build build
./build/kamus
```

Jika Windows tidak menemukan SDL2 saat runtime, tambahkan folder DLL SDL2 ke PATH atau letakkan `SDL2.dll` di samping `kamus.exe`.

Generator lain (misalnya Ninja) juga bisa dipakai lewat build manual di atas.

## Cheat sheet kata kunci

| English | Indonesia |
|---|---|
| insomnia | insomnia |
| amnesia | amnesia |
| vertigo | vertigo |
| cardiac arrest | henti jantung |
| placebo | plasebo |
| migraine | migrain |
| fracture | patah tulang |
| hemorrhage | perdarahan |
| hypertension | hipertensi |
| hypotension | hipotensi |
| dehydration | dehidrasi |
| seizure | kejang |
| stroke | stroke |
| asthma | asma |
| anemia | anemia |
| infection | infeksi |
| fever | demam |
| fainting | pingsan |
| heart attack | serangan jantung |
| heart failure progression | simulasi gagal jantung |
| x-ray | rontgen |
| nausea | mual |
| burn | luka bakar |

Kata `cardiac arrest` / `henti jantung` menampilkan EKG flatline dengan nada panjang "bereeeeeeep", `heart attack` / `serangan jantung` dan `stroke` menampilkan EKG/peringatan disertai beep-beep monitor. `simulasi gagal jantung` mulai dari kondisi stabil (sekitar 70-82 BPM yang berubah halus, beep-beep); tombol **Kondisi Mengancam** membuat detak melemah bertahap, detak lama tetap terlihat sampai layar menjadi garis lurus, nada monitor melambat lalu menjadi nada panjang, dan ilustrasi rontgen + siluet jantung berubah merah. Saat sudah flatline, klik jantung pasien di rontgen 2-4 kali (indikator cas di bawah monitor) untuk mengisi defibrilator: tiap klik berbunyi "cas", lalu saat penuh terdengar bunyi kejutan dan pasien bangun kembali. Tombol **Stabil** memulihkannya secara bertahap: detak baru tumbuh dari garis lurus sampai kembali normal, BPM naik pelan-pelan, dan suara kembali menjadi beep-beep. `x-ray` atau `rontgen` memicu ilustrasi X-ray yang juga menampilkan siluet jantung. Suara bisa dimatikan lewat checkbox di aplikasi.

### Easter egg per istilah

| Istilah | Easter egg yang ditampilkan |
|---|---|
| insomnia | Kartu informasi: definisi, gejala, penanganan awal |
| amnesia | Kartu informasi: definisi, gejala, penanganan awal |
| vertigo | Kartu informasi: definisi, gejala, penanganan awal |
| cardiac arrest | EKG flatline (henti jantung) |
| placebo | Kartu informasi: definisi, gejala, penanganan awal |
| migraine | Kartu informasi: definisi, gejala, penanganan awal |
| fracture | Kartu informasi: definisi, gejala, penanganan awal |
| hemorrhage | Kartu informasi: definisi, gejala, penanganan awal |
| hypertension | Kartu informasi: definisi, gejala, penanganan awal |
| hypotension | Kartu informasi: definisi, gejala, penanganan awal |
| dehydration | Kartu informasi: definisi, gejala, penanganan awal |
| seizure | Kartu informasi: definisi, gejala, penanganan awal |
| stroke | Peringatan stroke (FAST) + monitor |
| asthma | Kartu informasi: definisi, gejala, penanganan awal |
| anemia | Kartu informasi: definisi, gejala, penanganan awal |
| infection | Kartu informasi: definisi, gejala, penanganan awal |
| fever | Kartu informasi: definisi, gejala, penanganan awal |
| fainting | Kartu informasi: definisi, gejala, penanganan awal |
| heart attack | EKG tidak teratur (serangan jantung) |
| x-ray | Visualisasi X-ray |
| nausea | Kartu informasi: definisi, gejala, penanganan awal |
| burn | Kartu informasi: definisi, gejala, penanganan awal |
| heart failure progression | Simulasi gagal jantung (EKG + rontgen + defibrilator) |

Dengan pemetaan ini, EKG hanya muncul pada istilah yang memang berkaitan dengan jantung atau peringatan stroke, bukan pada semua kata.

Pasangan istilah simulasi: **`heart failure progression`** (English) dan **`simulasi gagal jantung`** (Indonesia). Mengetik salah satunya akan menampilkan terjemahan dari arah sebaliknya bila mode kamus yang dipilih tidak cocok, disertai keterangan kecil.

## Struktur utama
- `run` / `run.bat` - script build + jalankan otomatis.
- `include/HashMap.hpp` - implementasi Hash Map.
- `include/EasterEgg.hpp` - kelas dasar abstrak.
- `include/Gimmicks.hpp` - implementasi gimmick bertema medis (EKG, X-Ray, info, simulasi gagal jantung).
- `include/HeartMonitorSound.hpp` - suara monitor jantung (SDL audio, procedural): mode BEEP & FLATLINE.
- `src/main.cpp` - GUI, data kamus, pencarian, dan visualizer bucket.
- `libs/imgui/` - Dear ImGui dan backend SDL.

## Catatan
`HashMap.hpp` dipertahankan dari proyek awal. Visualizer menggunakan fungsi baca `size()`, `bucketCount()`, `loadFactor()`, `chainLength()`, dan `bucketHead()` yang telah tersedia di kelas tersebut.
