<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Exercice 1</title>
    <link rel="stylesheet" href="../styles/ex1.css">
</head>
<body>
    
    <h1>Exercice 1</h1>

    <!-- 1. Créez une page PHP avec une fonction adéquate permettant d'afficher, sous forme de liste non ordonnée, les carrés des nombres de 1 à 40 selon le format : -->

    <div class="container">
        <?php
            function square(){
                
                for($i = 1 ; $i < 41 ; $i++){
                    echo "
                        <p>
                            $i".'²'." = ".($i * $i)."
                        </p>
                    ";
                }

                return;
            }

            square();

        ?>
    </div>

</body>
</html>