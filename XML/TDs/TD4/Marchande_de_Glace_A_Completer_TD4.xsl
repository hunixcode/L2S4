<?xml version="1.0" encoding="UTF-8" ?>

<xsl:stylesheet version="1.0" 	xmlns:xsl="http://www.w3.org/1999/XSL/Transform">

<xsl:template match="/">
<!-- Attention: à l'intérieur de guillemets, il faut utiliser les guillemets simples: ' ' -->
<html>

	<head>
		<title> TD 4 - XPath - La marchande de glace </title>			
	</head>
	<body>
		<h1> <i> <b> TD 4 - XPath - La marchande de glace </b> </i> </h1>
		<br/>
		
		<h2> <i> <b>  1) Tous les parfums disponibles: </b> </i> </h2>

		<xsl:for-each  select="marchande/parfum[(@code = /marchande/baril/gout/@code)]">       <!-- Tapez votre requête XPath ici entre les guillemets -->
			<h3>- <xsl:value-of select="nom"/> </h3>
		</xsl:for-each>
		
		<h2>
			<i>
				<b>
					2) Tous les parfums manquants:
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/parfum[not(@code = /marchande/baril/gout/@code)]'>
			<h3>- <xsl:value-of select='nom'/></h3>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					3) La liste des foournisseurs utilisés (non uniques):
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/fournisseur[(@numero = /marchande/baril/origine/@ref_fab)]'>
			<h3>- <xsl:value-of select='nom'/> </h3>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					4) La list des noms des fournisseurs non-utilisés (non uniques):
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/fournisseur[not(@numero = /marchande/baril/origine/@ref_fab)]'>
			<h3>- <xsl:value-of select='nom'/></h3>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					5) La liste des noms des parfums qui ont au moins deux fournisseurs (nom et nombre de fournisseur:
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/parfum'>
			<xsl:if test='count(ref_fournisseur) >= 2'>
				<h3>- <xsl:value-of select='nom'/> : <xsl:value-of select='count(ref_fournisseur)'/> fournisseur</h3>
			</xsl:if>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					6) Tous les noms des cliets qui ont des allergies (numéro, nom, nombre d'allergies):
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/client'>
			<xsl:if test='count(ref_allergie) > 0'>
				<h3>- 
					<xsl:value-of select='@numero'/> : 
					<xsl:value-of select='nom'/> 
					(<xsl:value-of select='count(ref_allergie)'/>)
				</h3>
			</xsl:if>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					7) Tous les noms des clients qui n'ont aucune allergie:
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/client'>
			<xsl:if test='count(ref_allergie) = 0'>
				<h3>- 
					<xsl:value-of select='nom'/> 
				</h3>
			</xsl:if>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					8) Tous les noms des clients qui n'ont qu'une allergie:
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/client'>
			<xsl:if test='count(ref_allergie) = 1'>
				<h3>- 
					<xsl:value-of select='nom'/> 
				</h3>
			</xsl:if>
		</xsl:for-each>
		
		<h2>
			<i>
				<b>
					9) Tous les onms des clients qui sont allergiques au 'Pollen':
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/client[ref_allergie[@code = /marchande/allergene[text()="Pollen"]/@code]]'>
			<h3>- <xsl:value-of select='nom'/></h3>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					10) Toout les noms des allergènes auquel Mr Gauguin n'est pas sensible
				</b>
			</i>
		</h2>

		<h3>Les codes allergenes de Mr Gauguin</h3>

		<xsl:for-each select='marchande/allergene[(@code = /marchande/client[nom[text() = "Paul Gauguin"]]/ref_allergie/@code)]'>
			<h3>- <xsl:value-of select='@code'/></h3>
		</xsl:for-each>

		<h3>b) Les noms des autres</h3>

		<xsl:for-each select='marchande/allergene[not(@code = /marchande/client[nom[text() = "Paul Gauguin"]]/ref_allergie/@code)]'>
			<h3>- <xsl:value-of select='@code'/> - <xsl:value-of select='.'/></h3>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					11) Tous les allergenes des parfums disponibles:
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/allergene[@code = /marchande/baril/origine/ref_allergie/@code]'>
			<h3>- <xsl:value-of select='.'/></h3>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					12) Tous les parfums qui doivent etre re-commandés (nom et niveau):
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/parfum[@code = /marchande/baril/niveau[number(@limite) &gt; number()]/../gout/@code]'>
			<h3>- 
				<xsl:value-of select='nom'/> : 
				<xsl:value-of select="marchande/baril[gout/@code = current()/@code]/niveau"/>
			</h3>
		</xsl:for-each>

		<h2>
			<i>
				<b>
					13) Le nombre total de boules, de cornets et de pots vendus:
				</b>
			</i>
		</h2>

		<h3>- boules : <xsl:value-of select='sum(marchande/baril/nb_boules)'/></h3>
		<h3>- cornets : <xsl:value-of select='sum(marchande/baril/nb_cornets)'/></h3>
		<h3>- pots : <xsl:value-of select='sum(marchande/baril/nb_pots)'/></h3>

		<h2>
			<i>
				<b>
					14) Tous les parfums qui ont une valeur nutritive inférieure à 200 kCal (nom et valeur)
				</b>
			</i>
		</h2>

		<xsl:for-each select='marchande/parfum[@code = /marchande/baril[number(origine/val_nut) &lt; 200]/gout/@code]'>
			<h3>- <xsl:value-of select='.'/> <xsl:value-of select='/marchande/baril[gout/@code = current()/@code]/origine/val_nut'/> (kCal)</h3>
		</xsl:for-each>
		
		<h2>
			<i>
				<b>
					15) Valeur nutritive moyenne des parfums disponible
				</b>
			</i>
		</h2>

		<h3>- Moyenne = 
			<xsl:value-of select='sum(marchande/baril/origine/val_nut) div count(marchande/baril/origine/val_nut)'/>
		</h3>

		<h2>
			<i>
				<b>
					16) La liste dont la valeur nutritive est supérieur à la moyenne 
				</b>
			</i>
		</h2>

		<xsl:variable name='moyenne' select='sum(marchande/baril/origine/val_nut) div count(marchande/baril/origine/val_nut)'/>
		<xsl:for-each select='marchande/parfum[@code = /marchande/baril[number(origine/val_nut) &gt; number($moyenne)]/gout/@code]'>
			<h3>- 
				<xsl:value-of select='nom'/> : 
				<xsl:value-of select='/marchande/baril[gout/@code = current()/@code]/origine/val_nut'/> (kCal)
			</h3>
		</xsl:for-each>

	</body>
</html>

</xsl:template>

</xsl:stylesheet>