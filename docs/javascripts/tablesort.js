// Sortable data tables: a click on a column's header sorts the table by it (Zensical's recipe,
// authoring/data-tables). Tablesort loads before this file.
document$.subscribe(function () {
  document.querySelectorAll("article table:not([class])").forEach(function (table) {
    new Tablesort(table);
  });
});
