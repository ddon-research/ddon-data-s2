// Zoom on click for the pictures and the Mermaid diagrams.
// Pictures: the glightbox plugin (zensical.toml) wraps each image in a link, and the theme's
// GLightbox opens it over the page. Diagrams: the theme draws each Mermaid diagram into a closed
// shadow root, which no link wraps, so a click on one opens a GLightbox slide holding a copy of the
// drawn SVG. In both, @panzoom/panzoom zooms with the wheel or a pinch and pans by dragging; a
// double click restores the fit. GLightbox's own zoom is off: it zooms only an image wider than
// the screen, which an SVG never is. GLightbox and Panzoom load before this file.
(function () {
  "use strict";
  var roots = new WeakMap();
  var attach = Element.prototype.attachShadow;
  // The theme draws its diagrams once the page has loaded, after this file ran, so each diagram's
  // root is kept here as the theme attaches it.
  Element.prototype.attachShadow = function (init) {
    var root = attach.call(this, init);
    if (this.classList.contains("mermaid")) {
      roots.set(this, root);
      this.setAttribute("role", "button");
      this.setAttribute("aria-label", "Open the diagram large");
      this.tabIndex = 0;
    }
    return root;
  };

  function zoomable(target) {
    var panzoom = Panzoom(target, { minScale: 0.5, maxScale: 10 });
    target.parentElement.addEventListener("wheel", panzoom.zoomWithWheel);
    target.addEventListener("dblclick", function () {
      panzoom.reset();
    });
  }

  // The theme's GLightbox reads these options when it starts on a page with pictures.
  window.GLightboxOptions = {
    zoomable: false,
    draggable: false,
    afterSlideLoad: function (loaded) {
      var image = loaded.slide.querySelector(".gslide-image img");
      if (image) {
        zoomable(image);
      }
    },
  };

  var diagrams = null;
  function open(host) {
    var drawn = roots.get(host).querySelector("svg");
    if (!drawn) {
      return;
    }
    // The copy keeps the diagram's own <style>; a shadow root of its own keeps the page's styles
    // out, while the palette's light and dark variables still reach it.
    // Panzoom moves the SVG inside a parent element of its own.
    var frame = document.createElement("div");
    frame.className = "ddon-zoom-diagram";
    var stage = document.createElement("div");
    stage.style.width = "100%";
    stage.style.height = "100%";
    var svg = drawn.cloneNode(true);
    svg.removeAttribute("style");
    svg.setAttribute("width", "100%");
    svg.setAttribute("height", "100%");
    stage.appendChild(svg);
    frame.attachShadow({ mode: "open" }).appendChild(stage);
    // No selector: this instance opens only the diagram it is given, never the page's pictures.
    diagrams =
      diagrams ||
      GLightbox({ selector: false, elements: [], draggable: false, touchNavigation: false });
    diagrams.settings.afterSlideLoad = function () {
      zoomable(svg);
    };
    diagrams.setElements([{ content: frame, width: "95vw", height: "90vh" }]);
    diagrams.open();
  }

  function diagram(event) {
    var host = event.target instanceof Element ? event.target.closest("div.mermaid") : null;
    return host && roots.has(host) ? host : null;
  }
  document.addEventListener("click", function (event) {
    var host = diagram(event);
    if (host) {
      open(host);
    }
  });
  document.addEventListener("keydown", function (event) {
    var host = diagram(event);
    if (host && (event.key === "Enter" || event.key === " ")) {
      event.preventDefault();
      open(host);
    }
  });
})();
