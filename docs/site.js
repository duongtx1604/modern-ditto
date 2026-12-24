// The page uses the colors and the drawing of the picked theme
(function () {
	var root = document.documentElement, shot = document.querySelector('.shot'), buttons = document.querySelectorAll('.pick button');
	function pick(button) {
		var theme = button.dataset.theme;
		root.dataset.theme = theme;
		shot.src = shot.dataset.path + theme + '.webp';
		shot.alt = shot.dataset.alt.replace('%', button.textContent);
		buttons.forEach(function (b) { b.setAttribute('aria-pressed', b === button); });
	}
	buttons.forEach(function (b) { b.addEventListener('click', function () { pick(b); }); });
	pick(document.querySelector('[data-theme="' + (matchMedia('(prefers-color-scheme: light)').matches ? 'cherry-blossom' : 'starry-night') + '"]'));
})();
