// 文件: _static/fix-scroll.js
document.addEventListener("DOMContentLoaded", function () {
	const OFFSET = -80; // 顶部导航栏高度

	function scrollToElement(el) {
	  const y =
		el.getBoundingClientRect().top +
		window.pageYOffset +
		OFFSET;
	  window.scrollTo({ top: y, behavior: "auto" }); // auto：无动画
	}

	function handleHash(hash) {
	  if (!hash) return;
	  const id = decodeURIComponent(hash.substring(1));
	  const el = document.getElementById(id);
	  if (!el) return;

	  // requestAnimationFrame 确保布局稳定
	  requestAnimationFrame(() => scrollToElement(el));
	}

	// 1️⃣ 页面首次加载（带 hash）
	handleHash(window.location.hash);

	// 2️⃣ 拦截锚点点击（关键）
	document.addEventListener("click", function (e) {
	  const a = e.target.closest('a[href^="#"]');
	  if (!a) return;

	  e.preventDefault(); // ⛔ 阻止浏览器默认滚动

	  const hash = a.getAttribute("href");

	  // 更新 URL（不触发默认跳转）
	  if (hash !== window.location.hash) {
		history.pushState(null, "", hash);
	  }

	  handleHash(hash);
	});

	// 3️⃣ 处理浏览器前进 / 后退
	window.addEventListener("popstate", function () {
	  handleHash(window.location.hash);
	});
  });
