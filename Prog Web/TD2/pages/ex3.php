<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Exercice 3</title>
    <style>
        .slider-container { margin: 10px 0; }
        input[type=range] { width: 256px; }
    </style>
</head>
<body>

    <h1>Exercice 3</h1>

    <div class="slider-container">
        <label>Rouge : <span id="r-value">100</span></label><br>
        <input type="range" id="slider" min="0" max="255" value="100">
    </div>

    <div style="display:flex; align-items:flex-start;">
        <table id="color-table" style="border-collapse:collapse; border:none;">
            <?php for ($row = 0; $row < 64; $row++): ?>
            <tr>
                <?php for ($col = 0; $col < 64; $col++):
                    $g = $col * 4;
                    $b = $row * 4;
                ?>
                <td style="width:4px; height:4px; background-color:rgb(100,<?= $g ?>,<?= $b ?>); padding:0; border:none;"
                    data-g="<?= $g ?>" data-b="<?= $b ?>"
                    onmouseover="showColor(this)"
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
        let currentR = 100;

        document.getElementById('slider').addEventListener('input', function() {
            currentR = this.value;
            document.getElementById('r-value').textContent = currentR;

            fetch('ajax_ex3.php?r=' + currentR)
                .then(res => res.json())
                .then(data => {
                    currentR = data.r;
                    document.querySelectorAll('#color-table td').forEach(td => {
                        const g = td.dataset.g;
                        const b = td.dataset.b;
                        td.style.backgroundColor = `rgb(${currentR},${g},${b})`;
                    });
                });
        });

        function showColor(td) {
            const r = currentR;
            const g = parseInt(td.dataset.g);
            const b = parseInt(td.dataset.b);
            const hex = '#' +
                parseInt(r).toString(16).padStart(2, '0') +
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
