<?php
    session_start();
    $logged = isset($_SESSION['logged']) && $_SESSION['logged'] === true;
    if(!$logged){
        header('Location: login.php');
        exit;
    }
?>
    <div class="top-container">
        <div class="logged">
            <div>
                <?php
                    if($logged){
                        echo '<p class="logged">Connecté en tant que: ' . htmlspecialchars($_SESSION['username']) . '</p>';
                    }
                ?>
            </div>
            <a href="includes/logout.php" class="logout">Déconnexion</a>
        </div>
        <?php
            include 'includes/index_header.php';
        ?>
    </div>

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
                    echo '<div class="photo-container">';
                        echo '<img src="photos/' . htmlspecialchars($f) . '" alt="' . htmlspecialchars($f) . '">';
                        echo '<p>' . htmlspecialchars($f) . '</p>';
                    echo '</div>';
                    echo '<div class="comment-section">';
                        echo '<div class="comment-view">' . $comment . '</div>';
                        if ($logged) {
                            echo '<textarea class="comment-edit" style="display:none">' . htmlspecialchars($comment) . '</textarea>';
                            echo '<button class="btn-edit">Éditer</button>';
                            echo '<button class="btn-save" style="display:none">Sauvegarder</button>';
                        }
                    echo '</div>';    
                echo '</div>';
            }
        }
        closedir($handle);
        if (!$hasPhotos) {
            echo "<p>Aucune photo trouvée dans le dossier photos/.</p>";
        }
    ?>
    </div>

    <script src="index.js"></script>

<?php include 'includes/index_footer.php'; ?>
