<?php include 'includes/ex4_header.php'; ?>

    <div class="gallery">
    <?php
        $dir = __DIR__ . '/photos';
        $handle = opendir($dir);
        $hasPhotos = false;
        while ($f = readdir($handle)) {
            if (is_file($dir . '/' . $f)) {
                $hasPhotos = true;
                echo '<div class="photo-card">';
                echo '<img src="photos/' . htmlspecialchars($f) . '" alt="' . htmlspecialchars($f) . '">';
                echo '<p>' . htmlspecialchars($f) . '</p>';
                echo '</div>';
            }
        }
        closedir($handle);
        if (!$hasPhotos) {
            echo '<p>Aucune photo trouvée dans le dossier photos/.</p>';
        }
    ?>
    </div>

<?php include 'includes/ex4_footer.php'; ?>
