<?php
header('Content-Type: application/json');
require_once __DIR__ . '/includes/auth.php';

if (!is_authenticated()) {
    http_response_code(403);
    echo json_encode(['ok' => false, 'error' => 'Non authentifié']);
    exit;
}

if ($_SERVER['REQUEST_METHOD'] !== 'POST') {
    http_response_code(405);
    echo json_encode(['ok' => false, 'error' => 'Method not allowed']);
    exit;
}

$filename = isset($_POST['filename']) ? basename($_POST['filename']) : '';
$content  = isset($_POST['content'])  ? $_POST['content']           : '';

if ($filename === '') {
    http_response_code(400);
    echo json_encode(['ok' => false, 'error' => 'Missing filename']);
    exit;
}

$commentFile = __DIR__ . '/photos/' . pathinfo($filename, PATHINFO_FILENAME) . '.html';
file_put_contents($commentFile, $content);

echo json_encode(['ok' => true]);
