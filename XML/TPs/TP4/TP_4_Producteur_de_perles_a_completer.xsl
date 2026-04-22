<?xml version="1.0" encoding="UTF-8" ?>
<!DOCTYPE producteur [	
<!ENTITY stagiaire "Stagiaire">
<!ENTITY debutant "Debutant">
<!ENTITY greffeur "Greffeur">
<!ENTITY pinceur "Pinceur">
<!ENTITY specialiste "Specialiste">
<!ENTITY expert "Expert">
]>
<xsl:stylesheet version="1.0" 	xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
	xmlns:exsl="http://exslt.org/common"
	extension-element-prefixes="exsl">
	
	<xsl:template match="/producteur">
		
		<html>
			
			<head>
				<title> Le producteur de perles </title>			
			</head>
			<body>
				<h1> <i> <b> Mon entreprise est une perle </b> </i> </h1>
				<br/>
				
				<h2> <i> <b>  Liste des sites de fermes :</b> </i> </h2>
				<table border="1" style="width:60%" align="center">
					<col width="20%"/>
					<tr> 
						<td align="center"><h3><b> Site </b></h3></td>
						<td align="center"><h3><b> Nbre de nacres et perles :</b></h3></td>
						<td align="center"><h3><b> Employés :</b></h3></td>
					</tr>
					
					<xsl:apply-templates select='site'/>
					
					<tr> 
						<td align="center"><h4><b> Totaux &#160;&#160;&#160;</b></h4></td>
						<td align="left">
							
							<h4>* Nacres: 
								<xsl:value-of select='sum(site/nacres)'/>
							</h4>
							
							<!-- <ul>
												<xsl:for-each select='site/perles/@qualite'>
												<li>
												<h4>
												<xsl:value-of select='.'/>
												<xsl:value-of select='/producteur/site/perles[@qualite = current()]'/>												
												</h4>
												</li>
												</xsl:for-each>
												</ul> -->
							
							<ul>
								<li>
									<h4>
										- A:<xsl:value-of select='sum(/producteur/site/perles[@qualite = "A"])'/>
									</h4>
								</li>
								<li>
									<h4>
										- B:<xsl:value-of select='sum(/producteur/site/perles[@qualite = "B"])'/>
									</h4>
								</li>
								<li>
									<h4>
										- C:<xsl:value-of select='sum(/producteur/site/perles[@qualite = "C"])'/>
									</h4>
								</li>
								<li>
									<h4>
										- D:<xsl:value-of select='sum(/producteur/site/perles[@qualite = "D"])'/>
									</h4>
								</li>
							</ul>
							
						</td>
						
						<td>
							<h4 align="center">
								<xsl:value-of select='count(employe)'/> Employés
							</h4>
						</td>
						
					</tr>
				</table>
				<h2> <i> <b>  Liste des clients :</b> </i> </h2>
				<table border="1" style="width:70%" align="center">
					<col width="15%"/>
					<tr> 
						<td align="center"><h3><b> Nom du client </b></h3></td>
						<td align="center"><h3><b> Détails :</b></h3></td>
						<td align="center"><h3><b> Commandes :</b></h3></td>
					</tr>
					
					<xsl:apply-templates select='client'/>
					
				</table>
				
				<h2> <i> <b>  Grille des salaires :</b> </i> </h2>
				<table border="1" style="width:90%" align="center">
					<col width="20%"/>
					<tr> 
						<td align="center"><h3><b> Spécialité et niveau :</b></h3></td>
						<td align="center"><h3><b> Salaire de base :</b></h3></td>
						<td align="center"><h3><b> A la perle :</b></h3></td>
						<td align="center"><h3><b> A la nacre :</b></h3></td>
					</tr>
					
					<xsl:apply-templates select="salaire"/>
					
				</table>	
				
				<h2> <i> <b>  Salaires :</b> </i> </h2>
				<table border="1" style="width:90%" align="center">
					<col width="20%"/>
					<tr> 
						<td align="center"><h3><b> Employé :</b></h3></td>
						<td align="center"><h3><b> Salaire de base :</b></h3></td>
						<td align="center"><h3><b> Salaire annuel actuel :</b></h3></td>		
						<td align="center"><h3><b> Rappport actuel/base :</b></h3></td>							
						<td align="center"><h3><b> Salaire mensuel actuel moyen:</b></h3></td>							
					</tr>
					
					<xsl:apply-templates select="employe"/>
					
				</table>								
			</body>
		</html>
		
	</xsl:template>
	
	<xsl:template match = "site">
		
		<tr> 
			<td>
				<h4 align="center"> <xsl:value-of select='nom'/> </h4>
			</td>			
			<td>
				
				<h4>
					* Nacres : <xsl:value-of select='nacres'/>
				</h4>
				<h4>
					Perles :<br/>
					<ul>
						<xsl:for-each select='perles'>
							<li><xsl:value-of select='@qualite'/>: <xsl:value-of select='.'/></li>
						</xsl:for-each>
					</ul>
				</h4>
				
			</td>
			<td>
				<ul><xsl:choose>
						<xsl:when test='count(ref_employe) = 0'>
							<p>Aucun</p>
						</xsl:when>
						<xsl:otherwise>
							
							<xsl:for-each select='ref_employe'>
								<li>
									<xsl:value-of select='//employe[@numero = current()/@ref]/nom'/>
								</li>
							</xsl:for-each>
							
						</xsl:otherwise>
					</xsl:choose>
				</ul>
			</td>
		</tr>
	</xsl:template>
	
	<xsl:template match = "client">
		<tr> 
			
			<td>
				<h4 align="center">
					<xsl:value-of select='nom'/>
				</h4>
			</td>
			<td>
				<h4 align="center">
					<xsl:value-of select='details'/>
				</h4>
			</td>
			<td>
				<h4 align="center">
					Réglées et honorées : 
					<xsl:value-of select='count(//commande[ref_client/@ref = current()/@numero][@reglee = "o"][@honoree = "o"])'/>
				</h4>
				<h4 align="center">
					Réglées et non honorées : 
					<xsl:value-of select='count(//commande[ref_client/@ref = current()/@numero][@reglee = "o"][@honoree = "n"])'/>
				</h4>
				<h4 align="center">
					Non Réglées et non honorées : 
					<xsl:value-of select='count(//commande[ref_client/@ref = current()/@numero][@reglee = "n"][@honoree = "n"])'/>
				</h4>
				<h4 align="center">
					Non Réglées et honorées : 
					<xsl:value-of select='count(//commande[ref_client/@ref = current()/@numero][@reglee = "n"][@honoree = "o"])'/>
				</h4>
			</td>
			
		</tr>
	</xsl:template>
	
	<xsl:template match = "salaire">
		<tr> 
			
			<td>
				<h4 align="center">
					<xsl:value-of select="@specialite"/>-<xsl:value-of select="@niveau"/>
				</h4>
			</td>
			<td>
				<h4 align="center">
					<xsl:value-of select="base"/> XPF
				</h4>
			</td>
			<td>
				<h4 align="center">
					<xsl:value-of select="perles"/> XPF
				</h4>
			</td>
			<td>
				<h4 align="center">
					<xsl:value-of select="nacres"/> XPF
				</h4>
			</td>
		
		</tr>
	</xsl:template>
	
	<xsl:template match = "employe">
		<xsl:variable name="minWage" select="/producteur/salaire[@specialite = current()/contrat/@specialite][@niveau = current()/contrat/@niveau]"/>
		<tr>
			<td>
				<h4 align="center">
					<xsl:value-of select="nom"/>
				</h4>
			</td>
			<td>
				<h4 align="center">
					<xsl:value-of select="$minWage/base"/>
				</h4>
			</td>
			<xsl:variable name="realWage" select="$minWage/base + ($minWage/perles * current()/contrat/perles) + ($minWage/nacres * current()/contrat/nacres)"/>
			<td>
				<h4 align="center">
					<xsl:value-of select="$realWage"/>
				</h4>
			</td>
			<td>
				<h4 align="center">
					<xsl:value-of select="format-number(100 * ($realWage div $minWage/base)"/>%, 2)
				</h4>
			</td>
		</tr>
	</xsl:template>
	
</xsl:stylesheet>