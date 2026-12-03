# Automatic-Liquid-Filling-Machine
Prototype mesin pengisi cairan otomatis berbasis volume menggunakan ESP32, PLC Delta, dan HMI Weintek.

## 1. Deskripsi Proyek
Automatic Liquid Filling Machine merupakan sistem otomasi untuk mengisi cairan ke dalam botol berdasarkan volume yang ditentukan oleh operator.
Sistem menggunakan sensor aliran air (YF-S201) untuk membaca aliran cairan. ESP32 melakukan pengolahan data sensor dan pengendalian debit menggunakan PID. PLC Delta mengatur urutan proses dan interlock, sedangkan HMI Weintek digunakan sebagai antarmuka operator.

## 2. Tujuan
- Mengisi cairan berdasarkan setpoint volume.
- Mengendalikan debit menggunakan PID.
- Mengukur volume berdasarkan pulsa flow sensor.
- Mengintegrasikan ESP32 dengan PLC Delta.
- Menampilkan parameter proses melalui HMI.
- Menerapkan sistem alarm dan proteksi.

## 3. Komponen Utama
| Komponen | Fungsi |
|---|---|
| ESP32 | Pengendali PID dan pembacaan sensor |
| PLC Delta DVP | Sequence dan interlock |
| HMI Weintek | Antarmuka operator |
| YF-S201 | Sensor debit cairan |
| DC Pump 12V | Pompa cairan |
| MOSFET Driver | Pengendali daya pompa |
| Sensor Botol | Deteksi keberadaan botol |
| Power Supply | Catu daya sistem |

## 4. Prinsip Kerja
1. Operator memasukkan target volume melalui HMI.
2. PLC memeriksa kondisi sistem dan keberadaan botol.
3. PLC memberikan perintah RUN kepada ESP32.
4. Sensor YF-S201 mengirimkan pulsa sesuai aliran cairan.
5. ESP32 menghitung debit dan volume.
6. PID mengatur PWM pompa untuk menjaga debit sesuai setpoint.
7. Ketika volume mencapai target, ESP32 menghentikan pompa.
8. PLC memperbarui status dan jumlah pengisian.

## 5. Arsitektur Sistem
HMI Weintek
    |
    | Komunikasi PLC
    |
PLC Delta DVP
    |
    | Modbus RTU RS485
    |
ESP32
    |             |
    |             +--- PWM Driver --- DC Pump
    |
YF-S201 Flow Sensor

Catatan: implementasi komunikasi PLC-HMI dan PLC-ESP32 harus disesuaikan dengan perangkat dan konfigurasi aktual.

## 6. Parameter Awal
| Parameter | Nilai Awal |
|---|---|
| Target volume | 250 mL |
| Target debit | 1.5 L/min |
| Sampling PID | 50 ms |
| Sensor | YF-S201 |
| Kalibrasi sensor awal | 450 pulse/L |
| Komunikasi | Modbus RTU |
| Baud rate | 9600 bps |
| Data format | 8N1 |
| Slave ID ESP32 | 1 |

Nilai di atas merupakan asumsi awal untuk pengembangan prototipe. Nilai aktual wajib dikalibrasi dan diuji.

## 7. Struktur Repository
- `ESP32-Firmware/`: program pembacaan sensor dan PID.
- `PLC-Delta-Program/`: pemetaan I/O dan sequence PLC.
- `HMI-Weintek/`: rancangan tampilan HMI.
- `PID-Tuning/`: parameter dan metode tuning PID.
- `System-Identification/`: identifikasi model sistem.
- `Electrical-Wiring/`: panduan koneksi listrik.
- `Testing-Results/`: template hasil pengujian.

## 8. Pengembangan
Firmware dikembangkan menggunakan Arduino IDE dengan board ESP32.
Library yang diperlukan:
- ModbusRTU by Alexander Emelianov

## 9. Keselamatan
- Emergency Stop harus memutus energi aktuator melalui rangkaian keselamatan independen.
- Jangan mengandalkan program ESP32 atau PLC sebagai satu-satunya pengaman Emergency Stop.
- Gunakan fuse dan driver yang sesuai dengan arus pompa.
- Lindungi sambungan listrik dari cairan.
- Uji sistem tanpa cairan terlebih dahulu.

## 10. Status Proyek
Prototype / Development
Hasil pengujian dan parameter aktual akan ditambahkan setelah proses implementasi dan validasi.
