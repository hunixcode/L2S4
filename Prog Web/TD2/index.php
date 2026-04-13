<?php
session_start();
if(!isset($_SESSION['logged_in'])){
    header('Location: login.php');
    exit;
}
include 'includes/index_header.php';
?>

<div class="gallery">
    <?php
        $files = scandir('photos');
        foreach($files as $file){
            if($file === '.' || $file === '..') continue;
            echo '<div class="photo-card">';
                echo '<img src="photos/'.$file.'" alt="'.$file.'">';
            echo '</div>';
        }
    ?>
</div>

<?php include 'includes/index_footer.php'?>
