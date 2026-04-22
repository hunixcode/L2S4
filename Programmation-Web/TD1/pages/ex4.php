<?php include 'includes/ex4_header.php'; ?>

    <div class="gallery">
    <?php
        $dir = __DIR__ . '/photos';
        $handle = opendir($dir);
        $hasPhotos = false;
        $imageExts = ['jpg', 'jpeg', 'png', 'gif', 'webp', 'bmp'];
        while ($f = readdir($handle)) {
            $ext = strtolower(pathinfo($f, PATHINFO_EXTENSION));
            if (is_file($dir . '/' . $f) && in_array($ext, $imageExts)) {
                $hasPhotos = true;
                $commentFile = $dir . '/' . pathinfo($f, PATHINFO_FILENAME) . '.html';
                $comment = file_exists($commentFile) ? file_get_contents($commentFile) : '';
                echo '<div class="photo-card" data-filename="' . htmlspecialchars($f) . '">';
                echo '<img src="photos/' . htmlspecialchars($f) . '" alt="' . htmlspecialchars($f) . '">';
                echo '<p>' . htmlspecialchars($f) . '</p>';
                echo '<div class="comment-view">' . $comment . '</div>';
                echo '<textarea class="comment-edit" style="display:none">' . htmlspecialchars($comment) . '</textarea>';
                echo '<button class="btn-edit">Éditer</button>';
                echo '<button class="btn-save" style="display:none">Sauvegarder</button>';
                echo '</div>';
            }
        }
        closedir($handle);
        if (!$hasPhotos) {
            echo "<p>Aucune photo trouvée dans le dossier photos/.</p>";
        }
    ?>
    </div>

    <script src="ex4.js"></script>

<?php include 'includes/ex4_footer.php'; ?>
