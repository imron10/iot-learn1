<?php
require 'db.php';
$data =json_decode(file_get_contents('php://input'), true);
$suhu = $data['esp_suhu'] ?? null;
$kelembaban = $data['esp_kelembaban'] ?? null;
$device = $data['esp_device'] ?? 'ESP32_UNKNOWN';
$query = "INSERT INTO datasensor (esp_suhu, esp_kelembaban, esp_device) VALUES ('$suhu', '$kelembaban', '$device')";
if ($koneksi->query($query) === TRUE) {
    echo "Data berhasil disimpan: Suhu = $suhu, Kelembaban = $kelembaban, Device = $device";
} else {
    echo "Error: " . $query . "<br>" . $koneksi->error;
}