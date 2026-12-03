
# Electrical Wiring Guide

## 1. Catu Daya

Contoh pembagian tegangan:

- 12V DC: pompa dan solenoid sesuai spesifikasi.
- 5V DC: sensor flow dan ESP32 melalui regulator yang sesuai.
- 24V DC: PLC Delta dan HMI Weintek sesuai spesifikasi perangkat.

## 2. Flow Sensor YF-S201

| Kabel/Fungsi | Koneksi |
|---|---|
| VCC | Supply sensor sesuai spesifikasi |
| GND | Ground |
| Signal | ESP32 GPIO18 |

Periksa level tegangan sinyal sebelum dihubungkan ke ESP32. GPIO ESP32 tidak boleh menerima sinyal 5V secara langsung. Gunakan level shifter atau rangkaian pembagi tegangan yang sesuai jika diperlukan.

## 3. Pompa DC

ESP32 GPIO25 -> input PWM MOSFET driver.

ESP32 GPIO26 -> enable driver.

MOSFET driver -> pompa DC 12V.

Gunakan MOSFET logic-level yang sesuai dengan arus pompa. Pasang proteksi flyback yang sesuai untuk beban induktif dan topologi driver.

## 4. Komunikasi RS485

| ESP32 | RS485 Module |
|---|---|
| GPIO16 | RO |
| GPIO17 | DI |
| GPIO4 | DE dan RE |
| 3.3V | VCC sesuai spesifikasi modul |
| GND | GND |

RS485 A dan B dihubungkan ke terminal komunikasi PLC sesuai manual perangkat.

Periksa polaritas A/B dan kebutuhan resistor terminasi.

## 5. Proteksi

- Fuse sesuai arus beban.
- Proteksi polaritas terbalik.
- Flyback protection untuk beban induktif.
- Pemisahan kabel daya dan kabel sinyal.
- Enclosure tahan percikan air.
- Emergency Stop menggunakan rangkaian keselamatan independen.

## 6. Catatan Keselamatan

Lakukan pemeriksaan wiring sebelum memberi daya.

Emergency Stop harus memutus energi aktuator secara independen dari firmware. Jangan menjadikan perintah software sebagai satu-satunya pengaman.
