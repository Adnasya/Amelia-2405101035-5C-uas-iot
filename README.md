# Amelia-2405101035-5C-uas-iot
# Proyek UAS IoT - Sensor Jarak & Lampu Otomatis (ESP32 + MQTT + Node-RED)

- **Nama / NIM:** Amelia Dwi Anasya(2405101035)
- **Link Simulasi Wokwi:** https://wokwi.com/projects/484210939063477249
- **Broker MQTT:** `broker.hivemq.com` (Port `1883`)
- **Topik MQTT:** `uas_iot/ganti_nim_kamu/jarak`

## Cara Kerja
- Jika jarak benda **< 30 cm**, LED **NYALA**.
- Jika jarak benda **≥ 30 cm**, LED **MATI**.
- Data jarak dan status lampu dikirim setiap 1,5 detik dalam format JSON ke Node-RED melalui MQTT.
