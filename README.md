# cpp-robotics

Kumpulan proyek latihan C++17 untuk robotika. Tiap proyek berdiri sendiri; belum ada `CMakeLists.txt` di tingkat atas.

## Daftar project

| Project | Deskripsi |
|---|---|
| `matriks` | Library matriks 2D dengan operator overloading (asal folder: `library matriks 2D dengan operator overloading`). |
| `vector_project` | `MyVector` dan `MySmartPtr` buatan sendiri; ASan dan UBSan aktif secara default. |
| `serial_pipeline` | Baca frame dari port serial, proses dengan thread pool, catat ke log. |
| `cross_demo` | Statistik sederhana (mean, variance) dengan toolchain cross-compile aarch64. |
| `robot_transform` | Transformasi homogen 4x4 dan graf frame koordinat (Eigen). |
| `planner` | Perencanaan jalur A* dan RRT pada grid. |
| `pid_loop` | Kontroler PID pada loop periodik `timerfd` (Linux). |
| `aruco_pipeline` | Deteksi marker ArUco dan estimasi pose (OpenCV). |
| `mavlink_link` | Kirim dan terima MAVLink v2 lewat UDP dan TCP. |

## Dependensi

- CMake 3.14 atau lebih baru, compiler C++17, Linux
- Eigen 3.3+ (`libeigen3-dev`): `robot_transform`
- OpenCV 4.7+ (`libopencv-dev`): `aruco_pipeline`
- GoogleTest v1.14.0: **semua project** mengunduhnya lewat `FetchContent`, jadi tidak perlu dipasang manual
- Koneksi internet saat konfigurasi pertama (atau setelah `build/` dihapus): **semua project**
- `mavlink_link` juga butuh `git`; ia mengambil `c_library_v2` dari branch `master` (tidak dipin, hasil build bisa berubah)

## Build dan tes

Jalankan dari folder `cpp-robotics/`. Ganti `P` dengan nama project:

```bash
P=matriks
cmake -S $P -B $P/build && cmake --build $P/build && ctest --test-dir $P/build --output-on-failure
```

| Project | Perintah build dan tes |
|---|---|
| `matriks` | `cmake -S matriks -B matriks/build && cmake --build matriks/build && ./matriks/build/matrix_tests` |
| `vector_project` | `cmake -S vector_project -B vector_project/build && cmake --build vector_project/build && ctest --test-dir vector_project/build --output-on-failure` |
| `serial_pipeline` | `cmake -S serial_pipeline -B serial_pipeline/build && cmake --build serial_pipeline/build && ctest --test-dir serial_pipeline/build --output-on-failure` |
| `cross_demo` | `cmake -S cross_demo -B cross_demo/build && cmake --build cross_demo/build && ctest --test-dir cross_demo/build --output-on-failure` |
| `robot_transform` | `cmake -S robot_transform -B robot_transform/build && cmake --build robot_transform/build && ctest --test-dir robot_transform/build --output-on-failure` |
| `planner` | `cmake -S planner -B planner/build && cmake --build planner/build && ctest --test-dir planner/build --output-on-failure` |
| `pid_loop` | `cmake -S pid_loop -B pid_loop/build && cmake --build pid_loop/build && ctest --test-dir pid_loop/build --output-on-failure` |
| `aruco_pipeline` | `cmake -S aruco_pipeline -B aruco_pipeline/build && cmake --build aruco_pipeline/build && ctest --test-dir aruco_pipeline/build --output-on-failure` |
| `mavlink_link` | `cmake -S mavlink_link -B mavlink_link/build && cmake --build mavlink_link/build && ctest --test-dir mavlink_link/build --output-on-failure` |

`matriks`: tesnya program `main()` biasa, tidak terdaftar sebagai tes GoogleTest, sehingga `ctest` menampilkan "No tests were found". Jalankan binarinya langsung; kode keluar 0 berarti lulus.

Cross-compile `cross_demo` (butuh `g++-aarch64-linux-gnu`; belum diuji saat penggabungan):

```bash
cmake -S cross_demo -B cross_demo/build-arm64 -DCMAKE_TOOLCHAIN_FILE=cmake/aarch64-toolchain.cmake -DBUILD_TESTS=OFF
cmake --build cross_demo/build-arm64
```

Folder `cross_demo/build-arm64` dan `serial_pipeline/build-tsan` lama sudah dihapus karena menyimpan path lama. Keduanya bisa dibuat ulang (`build-arm64` dengan perintah di atas).

## Hasil tes terakhir (2026-11-27, g++ 15.2.0, CMake 4.2.3)

Versi dependensi: Eigen 3.4.0, OpenCV 4.10.0, GoogleTest 1.14.0, `c_library_v2` commit `95fe996` (2026-11-26).

| Project | Build | Jumlah tes CTest | Status |
|---|---|---|---|
| matriks | OK | 0 | PASSED (`matrix_tests` dijalankan langsung, exit 0) |
| vector_project | OK | 11 | PASSED |
| serial_pipeline | OK | 17 | PASSED |
| cross_demo | OK | 4 | PASSED (build native saja) |
| robot_transform | OK | 13 | PASSED |
| planner | OK | 10 | PASSED |
| pid_loop | OK | 6 | PASSED |
| aruco_pipeline | OK | 4 | PASSED |
| mavlink_link | OK | 14 | PASSED |
