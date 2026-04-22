<?php
    session_set_cookie_params(['httponly' => true, 'samesite' => 'Strict']);
    session_start();

    if($_SERVER['REQUEST_METHOD'] === 'POST'){
        $db = new PDO('sqlite:../dev.db');
        $stmt = $db->query("SELECT hashed_password FROM user WHERE id='1'");
        $data = $stmt->fetch();

        if($data && hash_equals($data['hashed_password'], hash('sha256', $_POST['pwd']))){
            session_regenerate_id(true);
            $_SESSION['logged_in'] = true;
            header('Location: ../index.php');
        } else {
            header('Location: ../login.php');
        }
    }
    exit;
?>