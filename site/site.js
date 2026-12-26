const $ = (selector, root = document) => root.querySelector(selector);
const $$ = (selector, root = document) => [...root.querySelectorAll(selector)];
const language = () => document.documentElement.dataset.lang;

function setLanguage(lang)
{
	const root = document.documentElement;
	root.lang = root.dataset.lang = lang;
	document.title = $("title").dataset[lang];
	for (const button of $$("[data-l]"))
		button.setAttribute("aria-pressed", button.dataset.l === lang);
	document.dispatchEvent(new Event("languagechange"));
}

for (const button of $$("[data-l]"))
	button.addEventListener("click", () =>
	{
		try { localStorage.setItem("lang", button.dataset.l); } catch { }
		setLanguage(button.dataset.l);
	});
document.addEventListener("DOMContentLoaded", () => setLanguage(language()));
