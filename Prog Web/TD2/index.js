document.querySelectorAll('.photo-card').forEach(card => {
    const view    = card.querySelector('.comment-view');
    const editor  = card.querySelector('.comment-edit');
    const editBtn = card.querySelector('.btn-edit');
    const saveBtn = card.querySelector('.btn-save');
    const filename = card.dataset.filename;

    editBtn.addEventListener('click', () => {
        editor.value = view.innerHTML;
        view.style.display    = 'none';
        editor.style.display  = 'block';
        editBtn.style.display = 'none';
        saveBtn.style.display = 'inline';
    });

    saveBtn.addEventListener('click', () => {
        const content = editor.value;
        fetch('save_comment.php', {
            method: 'POST',
            headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
            body: 'filename=' + encodeURIComponent(filename) + '&content=' + encodeURIComponent(content)
        })
        .then(res => res.json())
        .then(() => {
            view.innerHTML    = content;
            view.style.display    = 'block';
            editor.style.display  = 'none';
            editBtn.style.display = 'inline';
            saveBtn.style.display = 'none';
        });
    });
});
