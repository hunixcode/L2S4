<?xml version="1.0" encoding="UTF-8" ?>

<xsl:stylesheet version="1.0" 	xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
								xmlns:exsl="http://exslt.org/common"
								extension-element-prefixes="exsl">

	<xsl:template match="/bibliotheque">
	
		<html>
			<head>
				<title> La biblioth&#232;que ch&#233;rie des L3 </title>		
				<link rel="stylesheet" href="style.css"/>	
			</head>
			<body>

				<div class="navbar">
					<a href="../">HOME</a>
					<a href="../style.css">Style</a>
				</div>

				<section class="listeLivres">
					<h1>LISTE DES LIVRES</h1>
					<table class="tableLivres">
						<xsl:for-each select='livre'>
							<tr>
								<td><xsl:value-of select='@code'/></td>
								<td>
									<img class=''>
										<xsl:attribute name='src'>
											<xsl:value-of select='photo/@source'/>
										</xsl:attribute>
									</img>
								</td>
								<td><xsl:value-of select='titre'/> par <xsl:value-of select='auteur'/> 
									(
										Livre en
										<xsl:variable name='language' select='titre/@lang'/>
										<xsl:choose>
											<xsl:when test='$language = "En"'>
												<xsl:text>Anglais</xsl:text>
											</xsl:when>
											<xsl:otherwise>
												<xsl:text>Français</xsl:text>
											</xsl:otherwise>
										</xsl:choose>
									)
								</td>
								<td>Prix : <xsl:value-of select='prix[@devise="XPF"]'/> XPF</td>
							</tr>
						</xsl:for-each>
					</table>
				</section>
				<section class="totalValue">
					<div class="content">
						<h2>Valeur totale de la bibliothèque</h2>
						<p>- En XPF : 
							<xsl:value-of select='sum(livre/prix[@devise="XPF"])'/> XPF
						</p>
						<p>- En Euros : 
							<xsl:value-of select='sum(livre/prix[@devise="Euros"])'/> EUR
						</p>
					</div>
				</section>
				<section class="maxValue">
					<div class="content">
						<h2>Valeur Maximale de la bibliothèque</h2>
						<p>Le livre le plus chère coûte : 
							<xsl:for-each select='livre/prix[@devise="XPF"]'>
								<xsl:sort select='.' data-type='number' order='descending'/>
								<xsl:if test='position() = 1'>
									<xsl:value-of select='.'/>
								</xsl:if>
							</xsl:for-each>
							XPF
						</p>
						<p>Le livre le plus chère coûte : 
							<xsl:for-each select='livre/prix[@devise="Euros"]'>
								<xsl:sort select='.' data-type='number' order='descending'/>
								<xsl:if test='position() = 1'>
									<xsl:value-of select='.'/>
								</xsl:if>
							</xsl:for-each>
							EUR
						</p>
					</div>
				</section>
				<section class="maxValue">
					<div class="content">
						<h2>Valeur Minimale de la bibliothèque</h2>
						<p>Le livre le moins chère coûte : 
							<xsl:for-each select='livre/prix[@devise="XPF"]'>
								<xsl:sort select='.' data-type='number' order='ascending'/>
								<xsl:if test='position() = 1'>
									<xsl:value-of select='.'/>
								</xsl:if>
							</xsl:for-each>
							XPF
						</p>
						<p>Le livre le moins chère coûte : 
							<xsl:for-each select='livre/prix[@devise="Euros"]'>
								<xsl:sort select='.' data-type='number' order='ascending'/>
								<xsl:if test='position() = 1'>
									<xsl:value-of select='.'/>
								</xsl:if>
							</xsl:for-each>
							EUR
						</p>
					</div>
				</section>

				<footer>
					<p>- Dylan PETERANO 2026</p>
				</footer>

			</body>
		</html>

	</xsl:template>
	
</xsl:stylesheet>