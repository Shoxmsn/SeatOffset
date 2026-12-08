# SeatOffset

Bahasa: [English](../README.md) | [Português](README.pt-BR.md) | [Русский](README.ru.md) | **Bahasa Indonesia**

Menggeser posisi pengemudi di dalam setiap kendaraan, per model, tanpa mengedit .dff. Atur langsung di game lewat panel di layar (X / Y / Z dan ukuran langkah). Hanya kendaraan yang Anda atur yang ditulis ke `.ini`.

## Persyaratan

- GTA San Andreas Android **64-bit** (v2.10)
- AML (Android Mod Loader) / ZyZ ModLoader
- SAUtils (optional: adds the on/off item to the settings menu / opcional / опционально / opsional)

## Instalasi

1. Unduh `libSeatOffset64.so` dari halaman **Releases** (atau dari artifact Actions).
2. Salin ke folder `mods` game (mis. `Android_unprotected/data/com.rockstargames.gtasa/mods/`).
3. Jalankan game. File konfigurasi dibuat otomatis saat pertama kali dijalankan.

## Konfigurasi

`<AML config>/seatOffset/seatOffset.ini`

Di game: naik mobil sebagai pengemudi, ketuk **SEAT**, lalu gunakan `-` / `+` pada X, Y, Z. Ubah langkah (1, 0.5, 0.2, 0.1, 0.05, 0.01) dengan `<` `>`. X: + kanan / - kiri, Y: + depan / - belakang, Z: + atas / - bawah. Desimal boleh memakai titik atau koma. Menu pengaturan: **Seat Offset - Edit button** (ON/OFF). Format baris ini: `ID=X Y Z # nama`, mis. `596=0.1 0 0 # Police LS`.

## Kompilasi

Tidak perlu PC. Unggah repositori ke GitHub lalu jalankan workflow **Build** (tab Actions). Untuk merilis versi, buat tag seperti `v1.0`: file `.so` otomatis dilampirkan ke release. Lokal: `ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk`.

## Kredit

Header AML (`mod/`): RusJJ. Antarmuka SAUtils (`include/isautils.h`): RusJJ. File pihak ketiga tetap memakai lisensinya masing-masing.

## Lisensi

MIT: siapa pun boleh menggunakan, mengubah, dan mendistribusikan ulang kode ini. Lihat [LICENSE](../LICENSE).
