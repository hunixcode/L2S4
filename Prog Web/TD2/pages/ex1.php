<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Exercice 1</title>
    <link rel="stylesheet" href="../styles/ex1.css">
</head>
<body>

    <h1>Exercice 1</h1>

    <h2>1. Carrés de 1 à 40</h2>
    <?php
        function square() {
            echo "<ul>";
            for ($i = 1; $i <= 40; $i++) {
                echo "<li>{$i}² = " . ($i * $i) . "</li>";
            }
            echo "</ul>";
        }
        square();
    ?>

    <h2>2. Factorielles</h2>
    <?php
        function factorial($max) {
            echo "<ul>";
            $result = '1';
            for ($i = 1; $i <= $max; $i++) {
                $result = bcmul($result, (string)$i);
                echo "<li>{$i}! = {$result}</li>";
            }
            echo "</ul>";
        }
        // bcmath permet une précision arbitraire — on peut aller bien au-delà de 20
        // Sans bcmath, les entiers PHP (64-bit) débordent à partir de 21!
        factorial(40);
    ?>

</body>
</html>
