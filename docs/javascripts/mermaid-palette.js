// Appends the diagram categories' rules to the themeCSS Zensical gives Mermaid, so `:::foundation`
// and the other classes take the palette's light or dark pair from the page (var(--ddon-*), in
// stylesheets/ddon-palette.css). Mermaid must already be the global: the pinned script loads
// before this one. From DOCS-FEATURES-0's scratch shim, extended to the seven categories.
(function () {
  var categories = ["foundation", "framework", "application", "external", "data", "host", "refused"];
  var rules = categories.map(function (name) {
    return (
      "." + name + " > rect, ." + name + " > path, ." + name + " > polygon, ." + name + " > circle" +
      " { fill: var(--ddon-" + name + "-fill) !important; stroke: var(--ddon-" + name + "-stroke) !important; }" +
      "." + name + " .nodeLabel, ." + name + " text { color: var(--ddon-" + name + "-text) !important;" +
      " fill: var(--ddon-" + name + "-text) !important; }"
    );
  }).join("");
  var initialize = mermaid.initialize.bind(mermaid);
  mermaid.initialize = function (config) {
    var merged = Object.assign({}, config);
    merged.themeCSS = (config && config.themeCSS ? config.themeCSS : "") + rules;
    return initialize(merged);
  };
})();
