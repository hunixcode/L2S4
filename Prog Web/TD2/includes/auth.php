<?php
function is_authenticated() {
    if (empty($_COOKIE['auth']) || empty($_COOKIE['auth_check'])) {
        return false;
    }
    $hash = trim(file_get_contents(__DIR__ . '/../password.txt'));
    return hash_equals(hash('sha256', $_COOKIE['auth'] . $hash), $_COOKIE['auth_check']);
}
