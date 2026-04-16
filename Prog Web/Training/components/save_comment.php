<?php
    session_start();

    if (!isset($_SESSION['logged'])) {
        http_response_code(403);
        exit('Non autorisé');
    }

    if ($_SERVER['REQUEST_METHOD'] !== 'POST' || !isset($_POST['filename'], $_POST['content'])) {
        http_response_code(400);
        exit('Requête invalide');
    }

    $filename = basename($_POST['filename']);
    if (!preg_match('/^[a-zA-Z0-9_\-]+$/', $filename)) {
        http_response_code(400);
        exit('Nom de fichier invalide');
    }

    $commentFile = '../comments/' . $filename . '.html';
    file_put_contents($commentFile, $_POST['content']);

    header('Location: ../index.php');
    exit;
?>
