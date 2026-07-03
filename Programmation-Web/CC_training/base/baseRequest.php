<?php

try {
    $db = new PDO(
        "mysql:host=localhost;dbname=cc;charset=utf8mb4",
        "hunixcode",
        ""
    );
} catch (PDOException $e) {
    die("Error : " . $e->getMessage());
}

function countPersonnes() {
    global $db;
    return $db->query("SELECT COUNT(*) FROM Personne")->fetchColumn();
}

function searchPersonnes($params) {
    global $db;

    $filters = [
        'NomComplet' => 'LIKE',
        'Naissance'  => '=',
        'Deces'      => '=',
        'Genre'      => '=',
    ];

    $sql  = "SELECT * FROM Personne WHERE 1=1";
    $args = [];
    foreach ($filters as $col => $op) {
        if (!empty($params[$col])) {
            $sql .= " AND $col $op ?";
            if ($op === 'LIKE') {
                $args[] = "%" . $params[$col] . "%";
            } else {
                $args[] = $params[$col];
            }
        }
    }

    $stmt = $db->prepare($sql);
    $stmt->execute($args);
    return $stmt->fetchAll(PDO::FETCH_ASSOC);
}

function insertPersonne($p) {
    global $db;

    $nullIfEmpty = fn($v) => ($v === '' || $v === null) ? null : $v;

    $sql = "INSERT INTO Personne (NomComplet, Titres, Naissance, Deces, Genre, Pere, Mere)
            VALUES (?, ?, ?, ?, ?, ?, ?)";
    $stmt = $db->prepare($sql);
    $stmt->execute([
        $p['NomComplet'],
        $nullIfEmpty($p['Titres'] ?? null),
        $p['Naissance'],
        $nullIfEmpty($p['Deces'] ?? null),
        $p['Genre'],
        $nullIfEmpty($p['Pere'] ?? null),
        $nullIfEmpty($p['Mere'] ?? null),
    ]);
}
