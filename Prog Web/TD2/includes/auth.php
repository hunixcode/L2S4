<?php
    session_start();

    $db = new PDO('sqlite:../dev.db');

    $stmt = $db->prepare('SELECT hashed_password FROM user WHERE username = ?');
    $stmt->execute(['admin']);
    $data = $stmt->fetch();

    if($_SERVER['REQUEST_METHOD'] == 'POST' && isset($_POST['pwd'])){
        if($data && password_verify($_POST['pwd'], $data['hashed_password'])){
            $_SESSION['logged'] = true;
            header('Location: ../index.php');
            exit;
        } else {
            $_SESSION['login_error'] = 'Mot de passe incorrect';
            header('Location: ../login.php');
            exit;
        }
    } else {
        header('Location: ../login.php');
        exit;
    }
?>