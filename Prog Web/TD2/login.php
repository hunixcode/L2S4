<?php
    session_start();
    include 'includes/index_header.php';
    if(isset($_SESSION['logged'])){
        header('Location: ../index.php');
        exit;
    }
?>

    <style>

        .signSect {
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            height: 80vh
        }

        .login p {
            color: white;
            text-align: center;
            font-weight: 800;
            font-size: 32px;
        }

        .login {
            display: flex;
            flex-direction: column;
            width: max-content;
            border: solid 4.5px white;
            border-radius: 20px;
            padding: 2rem;
            align-items: center;
            justify-content: center;
        }

    </style>

    <section class='signSect'>

        <div class="login">

            <p>
                Admin
            </p>
            
            <form action="includes/auth.php" method='post'>
                <!-- a completer -->
                 <input type="password" name='pwd' placeholder="password">
                <button id="signIn">Submit</button>
            </form>

        </div>

    </section>

<?php include 'includes/index_footer.php'?>