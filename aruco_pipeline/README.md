# aruco_pipeline

Pipeline C++ untuk mendeteksi marker ArUco (dictionary `DICT_4X4_50`) dan memperkirakan posenya dengan OpenCV. Terdiri dari pustaka `vision_core`, pembuat marker `gen_marker`, demo webcam `detect_demo`, dan tes GoogleTest.

## Prasyarat

- `libopencv-dev` versi 4.7 atau lebih baru
- `cmake` (3.14 atau lebih baru)
- `g++` dengan dukungan C++17
- Koneksi internet saat konfigurasi pertama (GoogleTest diunduh otomatis)

```bash
sudo apt install libopencv-dev cmake g++
pkg-config --modversion opencv4   # harus 4.7 atau lebih baru
```

Sebagian distro lama menyediakan OpenCV di bawah 4.7. Dalam kasus itu, pakai distro yang lebih baru atau build OpenCV dari sumber.

## Build

```bash
cmake -S . -B build
cmake --build build -j
```

## Membuat marker

```bash
./build/gen_marker <id> <output.png>
./build/gen_marker 7 marker7.png
```

`id` harus antara 0 dan 49. PNG yang dihasilkan tidak punya tepi putih, jadi sisakan ruang putih di sekeliling marker saat mencetak. Tanpa itu marker sulit terdeteksi.

## Menjalankan demo webcam

```bash
./build/detect_demo <panjang_marker_m> [indeks_kamera]
./build/detect_demo 0.05      # marker 5 cm, kamera 0
./build/detect_demo 0.05 1    # marker 5 cm, kamera 1
```

Tekan `q` pada jendela video untuk keluar. Id dan posisi (x, y, z dalam meter) dicetak ke terminal.

**Penting:** `panjang_marker_m` harus sama dengan panjang sisi marker yang benar-benar tercetak (sisi kotak hitam, tanpa tepi putih), dalam meter. Ukur hasil cetaknya dengan penggaris. Nilai yang salah membuat jarak yang dihitung ikut salah.

Matriks kamera masih berupa perkiraan (belum dikalibrasi), jadi nilai pose hanya pendekatan.

Jika muncul peringatan frame terlalu gelap, cek penutup kamera, pencahayaan, atau coba indeks kamera lain.

## Menjalankan tes

```bash
./build/vision_tests
# atau
ctest --test-dir build --output-on-failure
```
