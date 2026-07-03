<?xml version="1.0" encoding="UTF-8" ?>

<xsl:stylesheet version="1.0"
    xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
    xmlns:exsl="http://exslt.org/common"
    xmlns:msxsl="urn:schemas-microsoft-com:xslt"
    exclude-result-prefixes="msxsl exsl">

<xsl:output method="html" encoding="UTF-8" indent="yes"/>

<xsl:template match="/marchande">

<html>
	<head>		
		<title> UPF - La Marchande de Glaces </title>		
		<link rel="stylesheet" type="text/css" href="style.css" />		
	</head>
	<body>
		<h1> <center><img src="Logo-UPF.jpg" alt="logoUPF" style="border-style: none;"/></center></h1>
		<div class="title">
		<br/>
			<h1><center><b>UPF - L2 Informatique - CCF 2025-2026</b></center></h1>
            <h1><center><i><b>La Marchande de Glaces</b></i></center></h1>
			<h1> <center><b> par Votre Nom </b> </center></h1>
		</div>
		<br/>
		<br/>
		<!-- Q1, template ci-dessous -->
		<div class="content">
			<h2> <i> <b> Q1) Liste des parfums ayant des fournisseurs : </b> </i><xsl:value-of select="count(parfum[count(ref_fournisseur) &gt; 0])"/></h2>
			
			<xsl:for-each select="parfum[count(ref_fournisseur) &gt; 0]">
				<div class="tableauxPos">
					<h4><xsl:value-of select="nom"/> (
						<xsl:value-of select="@code"/>
					)</h4>
					<img class=''>
						<xsl:attribute name='src'>
							<xsl:value-of select='photo/@source'/>
						</xsl:attribute>
					</img>
					<div class="info">
						<h4>Vendu par :
							<xsl:value-of select="count(ref_fournisseur)"/>
						</h4>
						<xsl:for-each select="/marchande/fournisseur[@numero = current()/ref_fournisseur/@code]">
							<p>- <xsl:value-of select="nom"/> (
								<xsl:value-of select="@numero"/>, 
								Fourni : <xsl:value-of select="nb_barils_fournis"/>, 
								PB : <xsl:value-of select="nb_barils_a_pb"/>
							)
							</p>
						</xsl:for-each>
					</div>
				</div>
			</xsl:for-each>	
		</div>
		<!-- Q2 -->
		<div class="content">
			<h2> <i> <b> Q2) Liste des parfums sans fournisseurs : </b> </i><xsl:value-of select="count(parfum[count(ref_fournisseur) = 0])"/></h2>

			<xsl:for-each select="parfum[count(ref_fournisseur) = 0]">
				<div class="tableauxNeg">
					<h4><xsl:value-of select="nom"/></h4>
					
					<img class=''>
						<xsl:attribute name='src'>
							<xsl:value-of select='photo/@source'/>
						</xsl:attribute>
					</img>

					<h4>
						PID : <xsl:value-of select="@code"/>
					</h4>

				</div>
			</xsl:for-each>

		</div>
		<!-- Q3 -->
		<div class="content">
			<h2> <i> <b> Q3) Liste des parfums en stock : </b> </i><xsl:value-of select="count(parfum[@code = /marchande/baril/@ref_parfum])"/> </h2>
			
				<xsl:for-each select="parfum[@code = /marchande/baril/@ref_parfum]">
					<div class="tableauxPos">
						<h4>
							<xsl:value-of select="nom"/> (
								<xsl:value-of select="/marchande/baril[@ref_parfum = current()/@code]/@code"/>
							)
						</h4>
						<h4>
							<xsl:value-of select="number(/marchande/baril[@ref_parfum = current()/@code]/niveau) * 100"/>%
						</h4>
						<img class=''>
							<xsl:attribute name='src'>
								<xsl:value-of select='photo/@source'/>
							</xsl:attribute>
						</img>
						<div>
							<h4 style="text-decoration: underline;">
								Allergènes :
							</h4>
							<ul>
								<xsl:for-each select="/marchande/allergene[@code = /marchande/baril[@ref_parfum = current()/@code]/donnees_fabricant/ref_allergie/@code]">
									<li>
										<xsl:value-of select="/marchande/allergene[@code = current()/@code]/@code"/>, 
										<xsl:value-of select="/marchande/allergene[@code = current()/@code]"/>, 
									</li>
								</xsl:for-each>
							</ul>
						</div>
						<h4><xsl:value-of select="/marchande/baril[@ref_parfum = current()/@code]/donnees_fabricant/val_nut"/> kCal</h4>
					</div>
				</xsl:for-each>

			</div>
		<!-- Q4 -->
		<xsl:variable name="refParfumsBarilsPresqueVides" select="/marchande/baril[niveau &lt; niveau/@limite]/@ref_parfum"/>
		<!-- Q5 -->
		<xsl:variable name="refParfumsBarilsPresqueVidesDistincts"
			select="/marchande/parfum[@code = $refParfumsBarilsPresqueVides]"
		/> 
		<!-- Q6 -->
		<div class="content">
			<h2> <i> <b> Q6) Liste distincte des parfums à re-commander : </b> </i> <xsl:value-of select="count($refParfumsBarilsPresqueVidesDistincts)"/></h2>

			<xsl:for-each select="$refParfumsBarilsPresqueVidesDistincts">
				<div class="tableauxNeg">
					<h4><xsl:value-of select="nom"/> (<xsl:value-of select="@code"/>)</h4>
					
					<img class=''>
						<xsl:attribute name='src'>
							<xsl:value-of select='photo/@source'/>
						</xsl:attribute>
					</img>

					<div>
						<h4 style="text-decoration: underline;">Fournisseur :</h4>
						<ul>
							<xsl:for-each select="/marchande/fournisseur[@numero = current()/ref_fournisseur/@code]">
								<li>- 
									<xsl:value-of select="@numero"/>, 
									<xsl:value-of select="nom"/> 
								</li>
							</xsl:for-each>
						</ul>
					</div>

					<div>
						<h5><xsl:value-of select="/marchande/baril[@ref_parfum = current()/@code]/nb_cornets"/> Cornets</h5>
						<h5><xsl:value-of select="/marchande/baril[@ref_parfum = current()/@code]/nb_pots"/> Pots</h5>
					</div>

				</div>
			</xsl:for-each>

		</div>
		<!-- Q7 -->
		<div class="content">
			<h2> <i> <b> Q7) Liste des clients : </b> </i> <!-- ! A compléter ! --></h2>
			
			<xsl:for-each select="/marchande/client">
				<div class="tableauxPos">
					<h4><xsl:value-of select="nom"/> (
						<xsl:value-of select="@numero"/>
					)</h4>
					<div>
						<h4 style="text-decoration:underline;">Allergies : </h4>
						<xsl:for-each select="/marchande/allergene[@code = current()/ref_allergie/@code]">
							<ul>
								<li>
									<xsl:choose>
										<xsl:when test="count(.) = 0">
											<xsl:text>Aucune allergie</xsl:text>	
										</xsl:when>
										<xsl:otherwise>
											<xsl:value-of select="."/>
										</xsl:otherwise>
									</xsl:choose>
								</li>
							</ul>
						</xsl:for-each>
					</div>
					<div>
						<h4>
							Preferes :
						</h4>
						<ul>
							<xsl:for-each select="prefere/@code">
								<li>- <xsl:value-of select="/marchande/parfum[@code = current()]/nom"/>
								(<xsl:value-of select="."/>)</li>
							</xsl:for-each>
						</ul>
					</div>
				</div>
			</xsl:for-each>

		</div>
		<div class="content">
		<!-- Q8 -->
		<!-- <xsl:variable name="refParfumsNonEnRupture" select=""/> -->
		<!-- <xsl:variable name="refParfumsRupture" select=""/> -->
			<h2> <i> <b> Q8) Liste des clients dont le parfum préféré manque : </b> </i> <!-- ! A compléter ! --></h2>
			<!-- ! A compléter ! -->		
		</div>
		<div class="content">
			<!-- Q9 -->
			<xsl:variable name="clientsBoules"> 
				<!-- ! A compléter ! -->
			</xsl:variable>
			<div  style='text-align: left'>
				<h3> <b> Q9-A) Le client qui a acheté le plus de boules de glace : </b> <!-- ! A compléter ! --> (<!-- ! A compléter ! -->) </h3>
				<h3> <b> Q9-B) Le client qui a acheté le moins de boules de glace : </b> <!-- ! A compléter ! --> (<!-- ! A compléter ! -->) </h3>
				<xsl:variable name="listeTotauxParfums"> 
					<!-- ! A compléter ! -->
				</xsl:variable>
				<xsl:variable name="listeTotauxParfumsTries"> 
					<!-- ! A compléter ! -->
				</xsl:variable>
				<h3> <b> Q9-C-1) Le parfum le plus vendu en tout : </b> <!-- ! A compléter ! --> (<!-- ! A compléter ! --> boules)</h3>
				<h3> <b> Q9-C-2) Le parfum vendu le moins vendu en tout : </b> <!-- ! A compléter ! --> (<!-- ! A compléter ! --> boules)</h3>
				<h3> <b> Q9-C-3) Les parfums invendus: </b> </h3>
				<h4>
				<!-- ! A compléter ! -->
				</h4>
			</div>
		</div>
		
		<h1><center><img src="Logo-UPF.jpg" alt="logoUPF"/></center></h1>
		</body>
</html>
</xsl:template>
<!-- ********************************************************************************************************************************* -->
<!-- *************************************************** Q1 TEMPLATE PARFUMS FOURNIS ************************************************* -->
<xsl:template name = "parfumFourni"> 
	<tr> 
		<td width="35%"> 
			<!-- ! A compléter ! -->									
		</td>							
	</tr>
</xsl:template>
<!-- *************************************************** Q2 TEMPLATE PARFUMS NON-FOURNIS *********************************************** -->
<xsl:template name = "parfumNonFourni"> 
	<tr> 
		<td width="25%"> 
			<!-- ! A compléter ! -->
		</td>									
	</tr>
</xsl:template>
<!-- *************************************************** Q3 TEMPLATE PARFUMS EN STOCK **************************************************** -->
<xsl:template name = "parfumEnStock"> 
	<tr> 
		<td width="25%"> 
			<!-- ! A compléter ! -->
		</td>		
	</tr>
</xsl:template>
<!-- *************************************************** Q6 TEMPLATE PARFUMS A RECOMMANDER ********************************************* -->
<xsl:template name = "parfumARecommander"> 
	<tr> 
		<td width="35%"> 
		<!-- ! A compléter ! -->
		</td>
	</tr>
</xsl:template>
<!-- *************************************************** Q7 TEMPLATE CLIENTS ************************************************************ -->
<xsl:template name = "client"> 
	<xsl:variable name="prefereCodes" select="current()/prefere/@code"/> 
	<tr> 
		<td width="15%"> 
			<!-- ! A compléter ! -->			
		</td>
	</tr>
</xsl:template>
<!-- *************************************************** Q8 TEMPLATE CLIENTS MECONTENTS **************************************************** -->
<xsl:template name = "clientMecontent"> 
	<xsl:variable name="prefereCodes" select="current()/prefere/@code"/> 
	<tr> 
		<td width="15%"> 
			<!-- ! A compléter ! -->							
		</td>
	</tr>
</xsl:template>
</xsl:stylesheet>
