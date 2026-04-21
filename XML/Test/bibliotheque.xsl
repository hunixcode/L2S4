<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
  <xsl:output method="html" indent="yes" encoding="UTF-8"/>

  <xsl:template match="/bibliotheque">
    <html>
      <head>
        <title>bibliotheque</title>
        <style>
          body { font-family: Arial, sans-serif; margin: 20px; background: #f5f5f5; }
          h1 { color: #2c3e50; border-bottom: 2px solid #3498db; padding-bottom: 5px; }
          table { border-collapse: collapse; width: 100%; background: white; box-shadow: 0 1px 3px rgba(0,0,0,0.1); }
          th { background: #3498db; color: white; padding: 10px; text-align: left; }
          td { padding: 8px; border-bottom: 1px solid #ddd; }
          tr:hover { background: #f0f8ff; }
          .list { display: flex; flex-wrap: wrap; gap: 15px; }
          .card { background: white; padding: 15px; border-radius: 8px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); min-width: 250px; }
          .card p { margin: 5px 0; }
        </style>
      </head>
      <body>
        <h1>bibliotheque</h1>
        <table>
          <thead>
            <tr>
          <th>livre</th>
          </tr>
          </thead>
          <tbody>
            <xsl:for-each select="catalogue">
              <tr>
          <td><xsl:value-of select="livre"/></td>
            </tr>
            </xsl:for-each>
          </tbody>
        </table>
      </body>
    </html>
  </xsl:template>
</xsl:stylesheet>
