<?php
session_start();
if(isset($_SESSION['logged_in'])){
    header('Location: index.php');
    exit;
}
include 'includes/index_header.php';
?>

<section class="login-section">
    <form action="includes/auth.php" method="post" class="form" id="form">
        <h2>Sign In</h2>
        <input type="password" name="pwd" id="pwd" placeholder="Enter your password...">
        <button type="submit">Submit</button>
    </form>
</section>

<?php include 'includes/index_footer.php'; ?>
