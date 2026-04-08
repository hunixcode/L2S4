<style>
    /* Temporary comment */
    body {
        padding: 3rem;
    }
</style>
<?php
$error = '';

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    $password = $_POST['password'] ?? '';
    $hash = trim(file_get_contents(__DIR__ . '/password.txt'));

    if (password_verify($password, $hash)) {
        $token = bin2hex(random_bytes(32));
        setcookie('auth', $token, time() + 3600, '/');
        setcookie('auth_check', hash('sha256', $token . $hash), time() + 3600, '/');
        header('Location: index.php');
        exit;
    } else {
        $error = 'Mot de passe incorrect.';
    }
}
?>
<?php include 'includes/index_header.php'; ?>

<section class="login-section">
    <h2>Se Connecter</h2>
    <?php if ($error): ?>
        <p class="login-error"><?= htmlspecialchars($error) ?></p>
    <?php endif; ?>
    <form method="POST" class="login-form">
        <input type="password" name="password" placeholder="Mot de passe" required>
        <button type="submit">Se Connecter</button>
    </form>
</section>

<?php include 'includes/index_footer.php'; ?>
