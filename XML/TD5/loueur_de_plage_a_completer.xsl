<?xml version="1.0" encoding="UTF-8" ?>

<xsl:stylesheet version="1.0" 	xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
								xmlns:exsl="http://exslt.org/common"
								extension-element-prefixes="exsl">

	<xsl:template match="/loueur">
	
		<html>
			
			<head>
				<title> Le loueur de plage - La revanche des sites </title>			
				<link rel="stylesheet" href="style.css"/>
			</head>
			<body>
				<h2>Table des équipements</h2>
				<div class="clients-container">
					<xsl:for-each select="client">
						<div class="client">
							<p>
								<xsl:value-of select="@code"/> ; 
								<xsl:value-of select="nom"/> ; 
								<xsl:variable name="eqId" select="preferred/@code"/>
								<xsl:variable name="result" select="/loueur/equipement[@etiquette = $eqId]/type"/>
								<xsl:choose>
									<xsl:when test="not($result)">
										<xsl:text> . </xsl:text>
									</xsl:when>
									<xsl:otherwise>
										<xsl:value-of select="$result"/>
									</xsl:otherwise>
								</xsl:choose>
								<!-- <xsl:for-each select="/loueur/equipement[@etiquette = '']"></xsl:for-each> -->
							</p>
						</div>
					</xsl:for-each>
				</div>
				<div class="table-equipement">
					<table>
						<tr>
							<th>Etiquette</th>
							<th>Type</th>
							<th>Modèle</th>
							<th>Prix</th>
						</tr>
						<xsl:for-each select="equipement">
							<tr>
								<td>
									<xsl:value-of select="@etiquette"/>
								</td>
								<td>
									<xsl:value-of select="type"/>
								</td>
								<td>
									<xsl:value-of select="modele"/>
								</td>
								<td>
									$<xsl:value-of select="format-number(number(prix[@devise = 'XPF']) div 93.69, '0.00')"/>
								</td>
							</tr>
						</xsl:for-each>
					</table>
					<p class="averagePrice">
						Le prix moyen des locations : 
						<xsl:variable name="total">
							<xsl:value-of select="sum(equipement/prix[@devise = 'XPF'])"/>
						</xsl:variable>
						<xsl:variable name="count">
							<xsl:value-of select="count(equipement/prix[@devise = 'XPF'])"/>
						</xsl:variable>
						<xsl:value-of select="format-number(($total div $count) div 93.69, '0.00')"/>
					</p>
				</div>
			</body>
		</html>

	</xsl:template>
</xsl:stylesheet>