#!/usr/bin/env python3
"""
Générateur de fichier XSL interactif à partir d'un XML.
Pose des questions à l'utilisateur pour déterminer le type de rendu souhaité.
"""

import os
import sys
import xml.etree.ElementTree as ET
from collections import OrderedDict


def ask(question, default=None, choices=None):
    """Pose une question à l'utilisateur et retourne sa réponse."""
    prompt = question
    if choices:
        prompt += f" [{'/'.join(choices)}]"
    if default is not None:
        prompt += f" (défaut: {default})"
    prompt += " : "

    while True:
        answer = input(prompt).strip()
        if not answer and default is not None:
            return default
        if choices and answer.lower() not in [c.lower() for c in choices]:
            print(f"  -> Choix invalide. Options: {', '.join(choices)}")
            continue
        if answer:
            return answer


def ask_yes_no(question, default="o"):
    """Pose une question oui/non."""
    answer = ask(question, default=default, choices=["o", "n"])
    return answer.lower() == "o"


def analyze_xml(xml_path):
    """Analyse le XML pour extraire sa structure."""
    tree = ET.parse(xml_path)
    root = tree.getroot()

    # Trouver l'élément répété le plus probable (les "items")
    children_counts = {}
    for child in root:
        tag = child.tag
        children_counts[tag] = children_counts.get(tag, 0) + 1

    # Élément répété = celui qui apparaît plusieurs fois
    repeated = [tag for tag, count in children_counts.items() if count > 1]
    item_tag = repeated[0] if repeated else (list(children_counts.keys())[0] if children_counts else None)

    # Extraire les champs d'un item
    fields = OrderedDict()
    attributes = OrderedDict()
    if item_tag is not None:
        sample = root.find(item_tag)
        if sample is not None:
            for attr in sample.attrib:
                attributes[attr] = True
            for field in sample:
                fields[field.tag] = True

    return {
        "root": root.tag,
        "item": item_tag,
        "fields": list(fields.keys()),
        "attributes": list(attributes.keys()),
    }


def build_html_table(info, title, selected_fields, selected_attrs, css_style):
    """Génère une XSL produisant une table HTML."""
    root = info["root"]
    item = info["item"]

    headers = ""
    cells = ""
    for attr in selected_attrs:
        headers += f"          <th>{attr}</th>\n"
        cells += f'          <td><xsl:value-of select="@{attr}"/></td>\n'
    for field in selected_fields:
        headers += f"          <th>{field}</th>\n"
        cells += f'          <td><xsl:value-of select="{field}"/></td>\n'

    return f"""<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
  <xsl:output method="html" indent="yes" encoding="UTF-8"/>

  <xsl:template match="/{root}">
    <html>
      <head>
        <title>{title}</title>
        <style>
{css_style}
        </style>
      </head>
      <body>
        <h1>{title}</h1>
        <table>
          <thead>
            <tr>
{headers}          </tr>
          </thead>
          <tbody>
            <xsl:for-each select="{item}">
              <tr>
{cells}            </tr>
            </xsl:for-each>
          </tbody>
        </table>
      </body>
    </html>
  </xsl:template>
</xsl:stylesheet>
"""


def build_html_list(info, title, selected_fields, selected_attrs, css_style):
    """Génère une XSL produisant une liste HTML de cartes."""
    root = info["root"]
    item = info["item"]

    item_content = ""
    for attr in selected_attrs:
        item_content += f'              <p><strong>{attr}:</strong> <xsl:value-of select="@{attr}"/></p>\n'
    for field in selected_fields:
        item_content += f'              <p><strong>{field}:</strong> <xsl:value-of select="{field}"/></p>\n'

    return f"""<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
  <xsl:output method="html" indent="yes" encoding="UTF-8"/>

  <xsl:template match="/{root}">
    <html>
      <head>
        <title>{title}</title>
        <style>
{css_style}
        </style>
      </head>
      <body>
        <h1>{title}</h1>
        <div class="list">
          <xsl:for-each select="{item}">
            <div class="card">
{item_content}          </div>
          </xsl:for-each>
        </div>
      </body>
    </html>
  </xsl:template>
</xsl:stylesheet>
"""


def build_text(info, selected_fields, selected_attrs):
    """Génère une XSL produisant du texte brut."""
    root = info["root"]
    item = info["item"]

    lines = ""
    for attr in selected_attrs:
        lines += f'      <xsl:text>{attr}: </xsl:text><xsl:value-of select="@{attr}"/><xsl:text>&#10;</xsl:text>\n'
    for field in selected_fields:
        lines += f'      <xsl:text>{field}: </xsl:text><xsl:value-of select="{field}"/><xsl:text>&#10;</xsl:text>\n'

    return f"""<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
  <xsl:output method="text" encoding="UTF-8"/>

  <xsl:template match="/{root}">
    <xsl:for-each select="{item}">
{lines}      <xsl:text>----------------------------------------&#10;</xsl:text>
    </xsl:for-each>
  </xsl:template>
</xsl:stylesheet>
"""


def build_xsl_fo(info, title, selected_fields, selected_attrs):
    """Génère une XSL-FO pour PDF."""
    root = info["root"]
    item = info["item"]

    rows = ""
    headers_fo = ""
    for attr in selected_attrs:
        headers_fo += f'            <fo:table-cell border="1pt solid black" padding="4pt" background-color="#cccccc"><fo:block font-weight="bold">{attr}</fo:block></fo:table-cell>\n'
        rows += f'            <fo:table-cell border="1pt solid black" padding="4pt"><fo:block><xsl:value-of select="@{attr}"/></fo:block></fo:table-cell>\n'
    for field in selected_fields:
        headers_fo += f'            <fo:table-cell border="1pt solid black" padding="4pt" background-color="#cccccc"><fo:block font-weight="bold">{field}</fo:block></fo:table-cell>\n'
        rows += f'            <fo:table-cell border="1pt solid black" padding="4pt"><fo:block><xsl:value-of select="{field}"/></fo:block></fo:table-cell>\n'

    return f"""<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0"
  xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
  xmlns:fo="http://www.w3.org/1999/XSL/Format">

  <xsl:template match="/{root}">
    <fo:root>
      <fo:layout-master-set>
        <fo:simple-page-master master-name="A4" page-height="29.7cm" page-width="21cm"
          margin="2cm">
          <fo:region-body/>
        </fo:simple-page-master>
      </fo:layout-master-set>

      <fo:page-sequence master-reference="A4">
        <fo:flow flow-name="xsl-region-body">
          <fo:block font-size="20pt" font-weight="bold" text-align="center" space-after="12pt">
            {title}
          </fo:block>

          <fo:table table-layout="fixed" width="100%">
            <fo:table-body>
              <fo:table-row>
{headers_fo}              </fo:table-row>
              <xsl:for-each select="{item}">
                <fo:table-row>
{rows}                </fo:table-row>
              </xsl:for-each>
            </fo:table-body>
          </fo:table>
        </fo:flow>
      </fo:page-sequence>
    </fo:root>
  </xsl:template>
</xsl:stylesheet>
"""


DEFAULT_CSS = """          body { font-family: Arial, sans-serif; margin: 20px; background: #f5f5f5; }
          h1 { color: #2c3e50; border-bottom: 2px solid #3498db; padding-bottom: 5px; }
          table { border-collapse: collapse; width: 100%; background: white; box-shadow: 0 1px 3px rgba(0,0,0,0.1); }
          th { background: #3498db; color: white; padding: 10px; text-align: left; }
          td { padding: 8px; border-bottom: 1px solid #ddd; }
          tr:hover { background: #f0f8ff; }
          .list { display: flex; flex-wrap: wrap; gap: 15px; }
          .card { background: white; padding: 15px; border-radius: 8px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); min-width: 250px; }
          .card p { margin: 5px 0; }"""


def select_items(question, items):
    """Permet de sélectionner plusieurs items dans une liste."""
    if not items:
        return []
    print(f"\n{question}")
    for i, it in enumerate(items, 1):
        print(f"  {i}. {it}")
    print(f"  (Entrée = tout sélectionner, ou ex: 1,3,4)")
    answer = input("Votre choix : ").strip()
    if not answer:
        return items
    try:
        indices = [int(x.strip()) - 1 for x in answer.split(",")]
        return [items[i] for i in indices if 0 <= i < len(items)]
    except ValueError:
        print("  -> Entrée invalide, tout est sélectionné par défaut.")
        return items


def main():
    print("=" * 60)
    print("  GÉNÉRATEUR DE FICHIER XSL À PARTIR D'UN XML")
    print("=" * 60)

    # 1. Fichier XML source
    xml_path = ask("Chemin du fichier XML source")
    if not os.path.isfile(xml_path):
        print(f"Erreur : fichier '{xml_path}' introuvable.")
        sys.exit(1)

    try:
        info = analyze_xml(xml_path)
    except ET.ParseError as e:
        print(f"Erreur de parsing XML : {e}")
        sys.exit(1)

    print(f"\nStructure détectée :")
    print(f"  - Élément racine : <{info['root']}>")
    print(f"  - Élément répété : <{info['item']}>")
    if info["attributes"]:
        print(f"  - Attributs : {', '.join(info['attributes'])}")
    if info["fields"]:
        print(f"  - Champs       : {', '.join(info['fields'])}")

    # 2. Type de rendu
    print("\nTypes de rendu disponibles :")
    print("  1. Table HTML")
    print("  2. Liste HTML (cartes)")
    print("  3. Texte brut")
    print("  4. PDF (XSL-FO)")
    output_type = ask("Choisissez le type de rendu", default="1", choices=["1", "2", "3", "4"])

    # 3. Titre (si HTML ou PDF)
    title = "Document"
    if output_type in ("1", "2", "4"):
        title = ask("Titre du document", default="Liste des éléments")

    # 4. Sélection des attributs / champs
    selected_attrs = []
    if info["attributes"]:
        if ask_yes_no("Inclure les attributs ?", default="o"):
            selected_attrs = select_items("Quels attributs ?", info["attributes"])

    selected_fields = []
    if info["fields"]:
        selected_fields = select_items("Quels champs afficher ?", info["fields"])

    # 5. Style CSS personnalisé (HTML uniquement)
    css_style = DEFAULT_CSS
    if output_type in ("1", "2"):
        if ask_yes_no("Utiliser un style CSS personnalisé ?", default="n"):
            primary = ask("Couleur principale (hex)", default="#3498db")
            bg = ask("Couleur de fond (hex)", default="#f5f5f5")
            css_style = DEFAULT_CSS.replace("#3498db", primary).replace("#f5f5f5", bg)

    # 6. Génération du XSL
    if output_type == "1":
        xsl = build_html_table(info, title, selected_fields, selected_attrs, css_style)
    elif output_type == "2":
        xsl = build_html_list(info, title, selected_fields, selected_attrs, css_style)
    elif output_type == "3":
        xsl = build_text(info, selected_fields, selected_attrs)
    else:
        xsl = build_xsl_fo(info, title, selected_fields, selected_attrs)

    # 7. Écriture
    default_out = os.path.splitext(xml_path)[0] + ".xsl"
    output_path = ask("Fichier XSL de sortie", default=default_out)

    with open(output_path, "w", encoding="utf-8") as f:
        f.write(xsl)

    print(f"\nFichier XSL généré : {output_path}")

    # 8. Lien XSL dans le XML ?
    if ask_yes_no("Ajouter la référence XSL dans le XML source ?", default="n"):
        with open(xml_path, "r", encoding="utf-8") as f:
            content = f.read()
        pi = f'<?xml-stylesheet type="text/xsl" href="{os.path.basename(output_path)}"?>\n'
        if "xml-stylesheet" in content:
            print("  -> Une référence xml-stylesheet existe déjà, non modifiée.")
        else:
            lines = content.split("\n", 1)
            if lines[0].startswith("<?xml"):
                new_content = lines[0] + "\n" + pi + (lines[1] if len(lines) > 1 else "")
            else:
                new_content = pi + content
            with open(xml_path, "w", encoding="utf-8") as f:
                f.write(new_content)
            print(f"  -> Référence ajoutée dans {xml_path}")

    print("\nTerminé.")


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nInterrompu.")
        sys.exit(1)
