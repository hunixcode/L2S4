<?php
include 'base/personne.php';

if ($_SERVER['REQUEST_METHOD'] === 'POST') {
    insertPersonne($_POST);
    header('Location: index.php');
    exit;
}

$searchResults = null;
if (isset($_GET['button'])) {
    $searchResults = searchPersonnes($_GET);
}

$nbPersonnes = countPersonnes();
$hommes      = getAllMen();
$femmes      = getAllWomen();
?>

<!DOCTYPE html>
<html>
  <head>
    <meta charset="utf-8">
    <title>Généalogie (<?= $nbPersonnes ?>)</title>
  </head>
  <body>

    <h1>Généalogie : <?= $nbPersonnes ?></h1>

    <h2>Ajouter une personne</h2>
    <form method='post'>
      <table>
        <tr>
          <td><label for="NomComplet">Nom complet</label>
          <td><input required id="NomComplet" name="NomComplet" type="text">
        </tr>
        <tr>
          <td><label for="Titres">Titres</label>
          <td><input id="Titres" name="Titres" type="text">
        </tr>
        <tr>
          <td><label for="Naissance">Année de naissance</label>
          <td><input required id="Naissance" name="Naissance" type="number">
        </tr>
        <tr>
          <td><label for="Deces">Année de décès</label>
          <td><input id="Deces" name="Deces" type="number">
        </tr>
        <tr>
          <td>Genre
          <td><label for="GenreH">Homme</label>
            <input id="GenreH" name="Genre" type="radio" value="Homme" required>
            <label for="GenreF">Femme</label>
            <input id="GenreF" name="Genre" type="radio" value="Femme" required>
        </tr>
        <tr>
          <td><label for="Pere">Père</label>
          <td>
            <select id="Pere" name="Pere">
              <option value="">— aucun —</option>
              <?php foreach ($hommes as $h): ?>
                <option value="<?= $h['Id'] ?>">
                  <?= htmlspecialchars($h['NomComplet']) ?> (<?= $h['Naissance'] ?>)
                </option>
              <?php endforeach; ?>
            </select>
        </tr>
        <tr>
          <td><label for="Mere">Mère</label>
          <td>
            <select id="Mere" name="Mere">
              <option value="">— aucune —</option>
              <?php foreach ($femmes as $f): ?>
                <option value="<?= $f['Id'] ?>">
                  <?= htmlspecialchars($f['NomComplet']) ?> (<?= $f['Naissance'] ?>)
                </option>
              <?php endforeach; ?>
            </select>
        </tr>
        <tr>
          <td>
          <td><input type="submit" name="button" value="Ajouter">
        </tr>
      </table>
    </form>

    <h2>Recherche</h2>
    <form method='get'>
      <table>
        <tr>
          <td><label for="sNomComplet">Nom complet contient</label>
          <td><input id="sNomComplet" name="NomComplet" type="text"
                     value="<?= htmlspecialchars($_GET['NomComplet'] ?? '') ?>">
        </tr>
        <tr>
          <td><label for="sNaissance">Année de naissance</label>
          <td><input id="sNaissance" name="Naissance" type="number"
                     value="<?= htmlspecialchars($_GET['Naissance'] ?? '') ?>">
        </tr>
        <tr>
          <td><label for="sDeces">Année de décès</label>
          <td><input id="sDeces" name="Deces" type="number"
                     value="<?= htmlspecialchars($_GET['Deces'] ?? '') ?>">
        </tr>
        <tr>
          <td>Genre
          <td>
            <label for="sGenreH">Homme</label>
            <input id="sGenreH" name="Genre" type="radio" value="Homme"
                   <?= (($_GET['Genre'] ?? '') === 'Homme') ? 'checked' : '' ?>>
            <label for="sGenreF">Femme</label>
            <input id="sGenreF" name="Genre" type="radio" value="Femme"
                   <?= (($_GET['Genre'] ?? '') === 'Femme') ? 'checked' : '' ?>>
        </tr>
        <tr>
          <td>
          <td><input type="submit" name="button" value="search">
        </tr>
      </table>
    </form>

    <?php if ($searchResults !== null): ?>
      <h2>Résultats (<?= count($searchResults) ?>)</h2>
      <?php if (count($searchResults) === 0): ?>
        <p>Aucune personne trouvée.</p>
      <?php else: ?>
        <table border="1" cellpadding="4">
          <tr>
            <th>Id</th><th>Nom complet</th><th>Titres</th>
            <th>Naissance</th><th>Décès</th><th>Genre</th>
          </tr>
          <?php foreach ($searchResults as $p): ?>
            <tr>
              <td><?= $p['Id'] ?></td>
              <td><?= $p['NomComplet'] ?></td>
              <td><?= $p['Titres'] ?? '' ?></td>
              <td><?= $p['Naissance'] ?></td>
              <td><?= $p['Deces'] ?? '' ?></td>
              <td><?= $p['Genre'] ?></td>
            </tr>
          <?php endforeach; ?>
        </table>
      <?php endif; ?>
    <?php endif; ?>

  </body>
</html>
