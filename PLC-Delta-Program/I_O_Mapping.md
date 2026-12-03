
# PLC Delta - I/O Mapping

## Digital Input

| Alamat | Nama | Fungsi |
|---|---|---|
| X0 | START | Tombol mulai |
| X1 | STOP | Tombol berhenti |
| X2 | BOTTLE_SENSOR | Deteksi botol |
| X3 | TANK_LEVEL | Deteksi level tangki |
| X4 | SAFETY_OK | Status rangkaian keselamatan |
| X5 | ESP32_FAULT | Status gangguan ESP32 |

## Digital Output

| Alamat | Nama | Fungsi |
|---|---|---|
| Y0 | PUMP_ENABLE | Enable pompa |
| Y1 | SOLENOID | Katup cairan |
| Y2 | CONVEYOR | Motor conveyor |
| Y3 | RUN_LAMP | Lampu operasi |
| Y4 | BUZZER | Alarm |

## Catatan

- Alamat di atas merupakan contoh untuk PLC Delta DVP.
- Pastikan tipe CPU dan modul ekspansi mendukung alamat yang digunakan.
- Emergency Stop harus memutus energi aktuator melalui safety relay atau rangkaian keselamatan yang sesuai.
- Jangan hanya mengandalkan input X4 untuk fungsi Emergency Stop.
