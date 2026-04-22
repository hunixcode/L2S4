<?php include 'components/header.php';
    session_start();
    $isLogged = isset($_SESSION['logged']);
    if($isLogged){
        echo '<button id="add" class="bx bxs-plus-circle"></button>';
        echo '<div class="logged">
        <p>Connecté</p>
        <a href="components/logout.php">Logout</a>
        </div>';
    }
?>

<main>

    

    <section class="gallery-section">

        <?php
            $folder = scandir("assets");
            foreach($folder as $file){
                if($file === '.' || $file === '..') continue;

                $basename = pathinfo($file, PATHINFO_FILENAME);
                $commentFile = "comments/" . $basename . ".html";
                $comment = file_exists($commentFile) ? file_get_contents($commentFile) : '';

                echo '<div class="img-container">';
                echo '<img src="assets/' . $file . '"/>';

                if ($comment !== '') {
                    echo '<div class="comment">' . $comment . '</div>';
                }

                if ($isLogged) {
                    $safeBasename = htmlspecialchars($basename, ENT_QUOTES);
                    echo '<button class="edit-btn" onclick="toggleEdit(\'' . $safeBasename . '\')">Éditer</button>';
                    echo '<form class="edit-form" id="edit-' . $safeBasename . '" action="components/save_comment.php" method="post">';
                    echo '<input type="hidden" name="filename" value="' . $safeBasename . '">';
                    echo '<textarea name="content">' . htmlspecialchars($comment) . '</textarea>';
                    echo '<button type="submit">Sauvegarder</button>';
                    echo '</form>';
                }

                echo '</div>';
            }
        ?>

    </section>
</main>

<script>
function toggleEdit(basename) {
    const form = document.getElementById('edit-' + basename);
    form.style.display = form.style.display === 'none' ? 'flex' : 'none';
}
</script>

<?php include 'components/footer.php'?>
