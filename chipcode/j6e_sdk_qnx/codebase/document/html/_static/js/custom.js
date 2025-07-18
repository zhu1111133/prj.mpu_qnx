$(document).ready(function () {
    $('a.image-reference').attr('target', '_blank');
  });

document.addEventListener("DOMContentLoaded", function () {
  const images = document.querySelectorAll("img");

  images.forEach(img => {
      img.classList.add("img-zoomable");
  });
});
