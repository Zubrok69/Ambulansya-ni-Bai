pal({
  k: "#12101d",
  D: "#202236",
  M: "#383d5b",
  G: "#5c6487",
  N: "#181a33",
  n: "#23284d",
  w: "#eef2fa",
  W: "#ffffff",
  g: "#cfd6e6",
  R: "#8f1d2c",
  r: "#e03546",
  h: "#ff7369",
  B: "#1d4b8f",
  b: "#3288e6",
  c: "#7ce0ff",
  O: "#9e4f1e",
  y: "#ffd04d",
  Y: "#fff3a8",
  E: "#1e6e48",
  e: "#59eb87"
})

sprite("results_panel", { w: 216, h: 142, outline: "k" },
  rect(0, 0, 216, 142, "D"),
  hline(0, 0, 216, "G"),
  vline(0, 0, 142, "G"),
  hline(0, 141, 216, "k"),
  vline(215, 0, 142, "k"),
  px(1, 1, "y"), px(214, 1, "y"), px(1, 140, "y"), px(214, 140, "y"),

  rect(4, 4, 208, 18, "R"),
  hline(4, 4, 208, "h"),
  hline(4, 21, 208, "k"),
  rect(10, 12, 5, 1, "W"), rect(12, 10, 1, 5, "W"),
  rect(201, 12, 5, 1, "W"), rect(203, 10, 1, 5, "W"),
  text(108, 9, "SHIFT RESULTS", "W", { scale: 2, align: "c", shadow: "k" }),

  rect(6, 26, 204, 92, "N"),
  box(6, 26, 204, 92, "M"),

  rect(12, 52, 148, 14, "n"),
  box(12, 52, 148, 14, "M"),
  rect(12, 68, 148, 20, "D"),
  box(12, 68, 148, 20, "M"),
  rect(12, 90, 148, 20, "D"),
  box(12, 90, 148, 20, "M"),

  rect(166, 52, 38, 58, "n"),
  box(166, 52, 38, 58, "M"),
  text(185, 57, "RANK", "y", { align: "c" }),

  rect(6, 122, 204, 14, "N"),
  box(6, 122, 204, 14, "M"),
  text(108, 127, "R: NEXT SHIFT     ESC: MENU", "c", { align: "c" })
)

sprite("banner_victory", { w: 136, h: 16, outline: "k" },
  rect(0, 0, 136, 16, "E"),
  hline(0, 0, 136, "e"),
  box(1, 1, 134, 14, "e"),
  text(68, 6, "SHIFT VICTORY!", "Y", { align: "c", shadow: "k" })
)

sprite("banner_draw", { w: 136, h: 16, outline: "k" },
  rect(0, 0, 136, 16, "O"),
  hline(0, 0, 136, "y"),
  box(1, 1, 134, 14, "y"),
  text(68, 6, "SHIFT DRAW!", "Y", { align: "c", shadow: "k" })
)

sprite("banner_defeat", { w: 136, h: 16, outline: "k" },
  rect(0, 0, 136, 16, "R"),
  hline(0, 0, 136, "h"),
  box(1, 1, 134, 14, "r"),
  text(68, 6, "SHIFT DEFEAT", "W", { align: "c", shadow: "k" })
)

sprite("rank_s", { w: 28, h: 28, outline: "k" },
  rect(0, 0, 28, 28, "O"),
  box(1, 1, 26, 26, "y"),
  rect(3, 3, 22, 22, "N"),
  text(14, 7, "S", "Y", { scale: 3, align: "c", shadow: "O" })
)

sprite("rank_a", { w: 28, h: 28, outline: "k" },
  rect(0, 0, 28, 28, "E"),
  box(1, 1, 26, 26, "e"),
  rect(3, 3, 22, 22, "N"),
  text(14, 7, "A", "e", { scale: 3, align: "c", shadow: "E" })
)

sprite("rank_b", { w: 28, h: 28, outline: "k" },
  rect(0, 0, 28, 28, "B"),
  box(1, 1, 26, 26, "c"),
  rect(3, 3, 22, 22, "N"),
  text(14, 7, "B", "c", { scale: 3, align: "c", shadow: "B" })
)

sprite("rank_c", { w: 28, h: 28, outline: "k" },
  rect(0, 0, 28, 28, "R"),
  box(1, 1, 26, 26, "r"),
  rect(3, 3, 22, 22, "N"),
  text(14, 7, "C", "h", { scale: 3, align: "c", shadow: "R" })
)

sheet("results_kit", ["results_panel", "banner_*", "rank_*"], { pad: 2 })
