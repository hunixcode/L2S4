<?php
    session_start();
    
    if($_SERVER['REQUEST_METHOD'] === 'POST'){
        $db = new PDO("sqlite:../dev.db");
        $request = $db->query("SELECT hashed_password FROM user WHERE username='admin'");
        $data = $request->fetch();

        if($data && hash_equals($data['hashed_password'], hash("sha256", $_POST['pwd']))){
            session_regenerate_id(true);
            $_SESSION['logged'] = true;
            header('Location: ../index.php');
        } else {
            header ('Location: ../pages/login.php');
        }
    } 

    exit;

?>