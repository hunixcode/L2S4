<?php
    session_start();
    if(isset($_SESSION['logged'])){
        header('Location: ../index.php');
        exit;
    }
?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Login page</title>
</head>
<body>
    <form action="../components/auth.php" method="post">
        <input type="password" name="pwd" id="pwd">
        <button type="submit">Submit</button>
    </form>
</body>
</html>