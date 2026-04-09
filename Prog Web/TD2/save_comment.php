<?php
    session_start();

    if (!isset($_SESSION['logged']) || $_SESSION['logged'] !== true) {
        http_response_code(403);
        echo json_encode(['error' => 'Non authentifié']);
        exit;
    }

    if ($_SERVER['REQUEST_METHOD'] !== 'POST' || !isset($_POST['filename']) || !isset($_POST['content'])) {
        http_response_code(400);
        echo json_encode(['error' => 'Paramètres invalides']);
        exit;
    }

    $filename = $_POST['filename'];
    $content = $_POST['content'];

    $photoDir = __DIR__ . '/photos';
    $photoPath = $photoDir . '/' . $filename;

    if (!file_exists($photoPath)) {
        http_response_code(404);
        echo json_encode(['error' => 'Photo non trouvée']);
        exit;
    }

    $commentFile = $photoDir . '/' . pathinfo($filename, PATHINFO_FILENAME) . '.html';

    if (file_put_contents($commentFile, $content) === false) {
        http_response_code(500);
        echo json_encode(['error' => 'Erreur lors de la sauvegarde']);
        exit;
    }

    echo json_encode(['success' => true]);
?>
