<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Exercice 5</title>
    <style>
        td, th { text-align: right; padding: 4px 8px; border: 1px solid #ccc; }
        th { background-color: #eee; }
    </style>
</head>
<body>

    <h1>Exercice 5</h1>

    <?php
        $x = 2;
        $y = 3;

        echo "<table>";

        // Première ligne : valeurs de x
        echo "<tr><th></th>";
        for ($j = $x; $j <= $x + 10; $j++) {
            echo "<th>{$j}</th>";
        }
        echo "</tr>";

        // Lignes suivantes : valeurs de y en première colonne, puis produits
        for ($i = $y; $i <= $y + 10; $i++) {
            echo "<tr><th>{$i}</th>";
            for ($j = $x; $j <= $x + 10; $j++) {
                echo "<td>" . ($i * $j) . "</td>";
            }
            echo "</tr>";
        }

        echo "</table>";
    ?>

</body>
</html>
