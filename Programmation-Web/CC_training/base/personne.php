<?php
require_once 'baseRequest.php';

function getAllWomen() {
    return searchPersonnes(["Genre" => "Femme"]);
}

function getAllMen() {
    return searchPersonnes(["Genre" => "Homme"]);
}
