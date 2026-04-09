    <div class="top-container">
        <?php
            session_start();
            include 'includes/index_header.php';
            if(isset($_SESSION['logged'])){
                header('Location: index.php');
                exit;
            }
            $error = $_SESSION['login_error'] ?? '';
            unset($_SESSION['login_error']);
        ?>    
    </div>

    <style>

        .signSect {
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            height: 70vh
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

        .login input {
            margin: 0.5rem 0;
            padding: 0.5rem;
            border: none;
            border-radius: 5px;
        }

        .login button {
            margin-top: 1rem;
            padding: 0.5rem 2rem;
            background-color: white;
            color: black;
            border: none;
            border-radius: 5px;
            cursor: pointer;
            font-weight: 600;
        }

        .login button:hover {
            background-color: #ccc;
        }

        .error {
            color: #ff6b6b;
            text-align: center;
            margin-top: 1rem;
        }

    </style>

    <section class='signSect'>

        <div class="login">

            <p>
                Admin
            </p>
            
            <form action="includes/auth.php" method='post'>
                <input type="password" name='pwd' placeholder="Password" required>
                <button id="signIn" type="submit">Se connecter</button>
            </form>

        </div>

    </section>

<?php include 'includes/index_footer.php'?>