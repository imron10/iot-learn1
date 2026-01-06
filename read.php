<?php
date_default_timezone_set('Asia/Makassar');
header('Content-Type: application/json');
header('Access-Control-Allow-Origin: *');
include 'db.php';

$sql = mysqli_query($koneksi, "SELECT * FROM datasensor ORDER BY id DESC LIMIT 1");
$data = mysqli_fetch_assoc($sql);

if ($data) {

    // waktu sekarang
    $now = time();

    // waktu terakhir dari database
    $last_time = strtotime($data['waktu']);

    // selisih dalam detik
    $diff = $now - $last_time;

    // threshold (detik)
    $threshold = 10;

    // tentukan status
    $status = ($diff <= $threshold) ? 'Connected' : 'Disconnected';

    echo json_encode([
        'suhu'        => $data['esp_suhu'] . '°C',
        'kelembaban'  => $data['esp_kelembaban'] . '%',
        'status'      => $status,
        'esp_device'  => $data['esp_device'],
        'last_update' => $data['waktu'],
        'delay'       => $diff
    ]);

} else {
    echo json_encode([
        'status' => 'Disconnected',
        'message' => 'No data found'
    ]);
}
