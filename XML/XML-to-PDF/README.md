# XML to PDF

Petit projet Java qui transforme un fichier XSL-FO en PDF avec Apache FOP.

## Contenu

- `src/xmltopdf/XMLtoPDF.java` : le programme Java lit `test.fo` et écrit `test.pdf` dans le dossier courant.
- `test.fo` : un petit document XSL-FO de test (sensé donner un style feuille A4, des fois ça bug).

## Prerequis

- Java (JDK) installé.
- Apache FOP téléchargé depuis https://xmlgraphics.apache.org/fop/download.html, puis décompressé quelque part, par exemple `~/Utils/fop-2.9/`.

**2 façons de lancer le projet :**

## Lancer avec NetBeans

1. Créer un projet Java with Ant dans NetBeans à l'emplacement de ce dossier.
2. Clic droit sur le projet > Properties > Libraries > Add JAR/Folder.
3. Ajouter tous les `.jar` de `fop-2.9/fop/build/` et de `fop-2.9/fop/lib/`.
4. Laisser `test.fo` à la racine du projet.
5. Run : le fichier `test.pdf` est généré à la racine.

## Lancer en ligne de commande

Depuis la racine du projet :

```bash
FOP=~/Utils/fop-2.9/fop
CP="$FOP/build/*:$FOP/lib/*"

javac -cp "$CP" -d build src/xmltopdf/XMLtoPDF.java
java  -cp "build:$CP" xmltopdf.XMLtoPDF
```

Le PDF est écrit dans `test.pdf`.
