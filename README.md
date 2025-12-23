# Smart Trash Bin System (ESP32)

Proyek ini adalah implementasi sistem tempat sampah pintar berbasis IoT menggunakan mikrokontroler **ESP32**. Sistem ini memiliki fitur buka-tutup otomatis menggunakan sensor ultrasonik dan pemantauan kapasitas sampah secara *real-time* dengan indikator LED, Buzzer, dan layar LCD.

## 📌 Fitur Utama
1.  **Pintu Otomatis (Touchless)**: Mendeteksi keberadaan tangan atau objek di depan tempat sampah untuk membuka tutup secara otomatis menggunakan motor servo.
2.  **Monitoring Kapasitas**: Mengukur ketinggian sampah di dalam tong secara terus-menerus.
3.  **Sistem Peringatan Bertingkat**:
    * **Aman**: Indikator LED Hijau.
    * **Setengah Penuh**: Indikator LED Kuning.
    * **Penuh**: Indikator LED Merah + Alarm Buzzer berbunyi.
4.  **Antarmuka Informatif**: Layar LCD 16x2 menampilkan status saat ini ("Silakan Buang", "Terima Kasih", atau status kapasitas).

## 🛠️ Perangkat Keras (Hardware)
Berikut adalah daftar komponen yang digunakan dalam skrip `STELL_FIX.ino`:

* **Mikrokontroler**: ESP32 Development Board
* **Aktuator**: Motor Servo (Standard/Micro)
* **Sensor**: 2x Sensor Ultrasonik HC-SR04 (Satu untuk pintu, satu untuk kapasitas)
* **Display**: LCD 16x2 dengan modul I2C
* **Indikator**:
    * LED (Hijau, Kuning, Merah)
    * Buzzer Aktif/Pasif

## 🔌 Konfigurasi Pin (Wiring)

Sesuai dengan definisi pada kode (`#define`), berikut adalah pemetaan pin ke ESP32:

| Komponen | Pin Modul | Pin ESP32 | Keterangan |
| :--- | :--- | :--- | :--- |
| **Sensor Pintu** | Trig | GPIO 5 | Deteksi objek luar |
| | Echo | GPIO 18 | |
| **Sensor Kapasitas** | Trig | GPIO 32 | Deteksi level sampah |
| | Echo | GPIO 33 | |
| **Servo** | Signal | GPIO 13 | Penggerak tutup |
| **Indikator** | LED Hijau | GPIO 15 | Status Aman |
| | LED Kuning | GPIO 2 | Status Setengah |
| | LED Merah | GPIO 4 | Status Penuh |
| | Buzzer | GPIO 23 | Alarm Suara |
| **LCD I2C** | SDA | GPIO 21 | Default I2C ESP32 |
| | SCL | GPIO 22 | Default I2C ESP32 |

## 💻 Prasyarat Software & Library
Pastikan Anda telah menginstal **Arduino IDE** dan menambahkan board manager ESP32. Instal library berikut melalui *Library Manager*:

1.  **LiquidCrystal I2C** (oleh Frank de Brabander atau sejenisnya)
2.  **ESP32Servo** (oleh Kevin Harrington)

## ⚙️ Logika Sistem

### 1. Mekanisme Pintu (Servo)
* **Buka**: Jika jarak sensor pintu (`distDoor`) terdeteksi **< 15 cm**, servo bergerak ke **180 derajat**.
* **Tutup**: Jika tidak ada objek, servo kembali ke posisi **0 derajat**.

### 2. Logika Indikator Kapasitas
Sistem membaca jarak dari tutup ke tumpukan sampah (`distCap`):

| Jarak Sampah (cm) | Status LCD | LED Aktif | Buzzer |
| :--- | :--- | :--- | :--- |
| **> 11 cm** | `AMAN [OK]` | 🟢 Hijau | Mati |
| **5 - 11 cm** | `TERISI SETENGAH` | 🟢 Hijau, 🟡 Kuning | Mati |
| **< 5 cm** | `PENUH! BUANG!` | 🟢 Hijau, 🟡 Kuning, 🔴 Merah | **Menyala** (Beep interval 2 detik) |

## 🚀 Cara Penggunaan
1.  Rakit komponen sesuai tabel konfigurasi pin.
2.  Buka file `STELL_FIX.ino` di Arduino IDE.
3.  Hubungkan ESP32 ke komputer.
4.  Pilih Board "DOIT ESP32 DEVKIT V1" (atau sesuai board Anda) dan Port yang sesuai.
5.  Klik tombol **Upload**.

---
*Dokumentasi ini dibuat berdasarkan analisis kode sumber `STELL_FIX.ino`.*
