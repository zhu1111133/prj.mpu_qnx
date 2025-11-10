// 文件: _static/fix-scroll.js
document.addEventListener("DOMContentLoaded", function () {
	if (window.location.hash) {
	  const id = window.location.hash.substring(1);
	  const el = document.getElementById(id);
	  if (el) {
		// 延迟处理以确保页面加载完
		setTimeout(() => {
		  const yOffset = -80;  // 顶部导航栏高度偏移（你可以微调）
		  const y = el.getBoundingClientRect().top + window.pageYOffset + yOffset;
		  window.scrollTo({ top: y, behavior: 'smooth' });
		}, 100);
	  }
	}
  
	// 监听 hashchange（页面内跳转）
	window.addEventListener("hashchange", function () {
	  const id = window.location.hash.substring(1);
	  const el = document.getElementById(id);
	  if (el) {
		setTimeout(() => {
		  const yOffset = -80;
		  const y = el.getBoundingClientRect().top + window.pageYOffset + yOffset;
		  window.scrollTo({ top: y, behavior: 'smooth' });
		}, 100);
	  }
	});
  });
  