# PLC Sequence Logic

## State 0 - IDLE

- Pompa OFF.
- Solenoid OFF.
- Conveyor OFF.
- Menunggu tombol START.
- Memastikan kondisi SAFETY_OK.

## State 1 - CHECK CONDITION

Periksa:
- Botol tersedia.
- Tangki memiliki cairan.
- Tidak ada alarm.
- ESP32 siap berkomunikasi.

Jika kondisi terpenuhi, lanjut ke state 2.

## State 2 - FILLING

- PLC mengirim perintah RUN ke ESP32 melalui Modbus.
- ESP32 mengaktifkan kontrol PID.
- Flow sensor mengirim pulsa.
- ESP32 menghitung volume aktual.

## State 3 - COMPLETE

- ESP32 menghentikan pompa saat volume target tercapai.
- PLC membaca status proses.
- PLC menutup solenoid jika digunakan.
- Counter produksi bertambah.

## State 4 - ALARM

Jika terjadi:
- Sensor tidak menghasilkan pulsa.
- Komunikasi Modbus gagal.
- Tangki kosong.
- Safety circuit tidak OK.

Maka:
- Pompa dinonaktifkan.
- Solenoid ditutup.
- Alarm ditampilkan di HMI.
- Sistem menunggu pemeriksaan dan reset manual.

## Sequence Diagram

IDLE
  |
START
  |
CHECK CONDITION
  |
FILLING
  |
TARGET VOLUME REACHED
  |
COMPLETE
  |
IDLE

Setiap state harus memiliki kondisi timeout dan transisi kegagalan.
