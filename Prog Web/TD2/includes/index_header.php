<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Album photo</title>
    <link rel="stylesheet" href="../styles/index.css">
</head>
<body>
    <header>
        <h1>Album photo</h1>
        <?php
            if(isset($_SESSION['logged_in'])){
                echo '<a href="includes/logout.php" class="logout">Logout</a>';
            } else {
                echo '<a href="login.php" class="login">Sign In</a>';
            }
        ?>
    </header>
    <main>
