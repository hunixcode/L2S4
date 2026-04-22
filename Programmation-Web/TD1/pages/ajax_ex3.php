<?php
header('Content-Type: application/json');
$r = isset($_GET['r']) ? max(0, min(255, (int)$_GET['r'])) : 100;
echo json_encode(['r' => $r]);
