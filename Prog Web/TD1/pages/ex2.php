<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Exercice 2</title>
</head>
<body>

    <h1>Exercice 2</h1>

    <div style="display:flex; align-items:flex-start;">
        <table id="color-table" style="border-collapse:collapse; border:none;">
            <?php for ($row = 0; $row < 64; $row++): ?>
            <tr>
                <?php for ($col = 0; $col < 64; $col++):
                    $r = 100;
                    $g = $col * 4;
                    $b = $row * 4;
                ?>
                <td style="width:4px; height:4px; background-color:rgb(<?= $r ?>,<?= $g ?>,<?= $b ?>); padding:0; border:none;"
                    onmouseover="showColor(<?= $r ?>,<?= $g ?>,<?= $b ?>)"
                    onmouseout="hideColor()"></td>
                <?php endfor; ?>
            </tr>
            <?php endfor; ?>
        </table>

        <div id="color-info" style="display:none; width:150px; height:100px; margin-left:20px; border:1px solid #ccc; padding:8px; box-sizing:border-box;">
            <div id="color-preview" style="width:100%; height:55px;"></div>
            <p id="color-code" style="font-size:11px; margin-top:6px; font-family:monospace;"></p>
        </div>
    </div>

    <script>
        function showColor(r, g, b) {
            const hex = '#' +
                r.toString(16).padStart(2, '0') +
                g.toString(16).padStart(2, '0') +
                b.toString(16).padStart(2, '0');
            document.getElementById('color-info').style.display = 'block';
            document.getElementById('color-preview').style.backgroundColor = `rgb(${r},${g},${b})`;
            document.getElementById('color-code').textContent = `rgb(${r}, ${g}, ${b})\n${hex.toUpperCase()}`;
        }
        function hideColor() {
            document.getElementById('color-info').style.display = 'none';
        }
    </script>

</body>
</html>
