// City Street Props & Rooftop Details for Ambulansya ni Bai

pal({
  k: "#090a0e", // crisp black outline
  w: "#f2f4f8", // crisp white
  s: "#7b8496", // steel light
  S: "#4a505e", // steel dark
  d: "#1d222e", // dark metal / shadow
  g: "#63b856", // bush light green
  G: "#3b8038", // bush mid green
  D: "#235228", // bush dark green
  t: "#c96e46", // terracotta light
  T: "#94482b", // terracotta dark
  r: "#e03848", // red (flowers / awning / ER)
  R: "#a32230", // dark red
  y: "#ffd559", // yellow (flowers / sign / neon)
  o: "#ff8c2e", // orange (cone / stall)
  b: "#388bff", // blue (vending / awning)
  c: "#5ce1ff", // cyan (glass / glow)
  p: "#ff6ea8", // pink flowers
  n: "#b88a58", // wood light
  N: "#7a5632", // wood dark
});

// 1. Rectangular Flowerpot filled with Bush & Flowers (28x18)
sprite("prop_flower_planter", { w: 28, h: 18 },
  // Rectangular terracotta planter box (bottom half)
  rect(2, 8, 24, 9, "T"),
  box(1, 7, 26, 11, "k"),
  rect(2, 8, 24, 3, "t"),
  hline(2, 8, 24, "y"),
  // Subtle brick/panel seams on planter front
  vline(9, 11, 5, "k"), vline(18, 11, 5, "k"),
  // Lush bush filling top of planter (y=2..9)
  rect(3, 4, 22, 6, "D"),
  circ(7, 6, 4, "G"), circ(14, 5, 5, "G"), circ(20, 6, 4, "G"),
  circ(6, 5, 2, "g"), circ(13, 4, 3, "g"), circ(19, 5, 2, "g"),
  // Crisp top outline around foliage
  hline(5, 1, 18, "k"),
  px(4, 2, "k"), px(23, 2, "k"),
  // Colorful flower clusters (red, yellow, pink)
  rect(5, 4, 2, 2, "r"), px(6, 4, "y"),
  rect(11, 3, 2, 2, "p"), px(12, 3, "w"),
  rect(16, 4, 2, 2, "y"), px(16, 4, "o"),
  rect(20, 4, 2, 2, "r"), px(21, 4, "w"),
  rect(8, 5, 2, 2, "p"), rect(14, 5, 2, 2, "y")
);

// 2. Glowing Vending Machine (16x24)
sprite("prop_vending_machine", { w: 16, h: 24 },
  rect(2, 1, 12, 21, "b"),
  box(1, 0, 14, 23, "k"),
  hline(2, 1, 12, "c"),
  // Glowing drink display window
  rect(3, 3, 8, 11, "d"),
  rect(4, 4, 6, 9, "c"),
  hline(4, 6, 6, "w"), hline(4, 9, 6, "w"),
  hline(5, 5, 2, "r"), hline(8, 5, 2, "y"), hline(5, 8, 2, "g"), hline(8, 8, 2, "r"),
  // Coin/button strip on right
  rect(12, 4, 2, 8, "S"),
  hline(12, 6, 2, "y"), hline(12, 8, 2, "r"),
  // Dispenser tray
  rect(3, 16, 10, 4, "d"),
  box(3, 16, 10, 4, "k")
);

// 3. Covered Bus Stop Shelter (32x24)
sprite("prop_bus_stop", { w: 32, h: 24 },
  // Support posts
  rect(3, 6, 2, 17, "S"), rect(27, 6, 2, 17, "S"),
  // Glass back panel
  rect(5, 7, 22, 10, "d"),
  rect(6, 8, 20, 8, "c"),
  hline(6, 9, 20, "w"),
  // Wooden bench inside
  rect(7, 15, 18, 4, "n"),
  box(6, 14, 20, 6, "k"),
  hline(7, 15, 18, "y"),
  // Slanted shelter roof
  rect(1, 2, 30, 5, "s"),
  box(0, 1, 32, 7, "k"),
  hline(1, 2, 30, "w"),
  // Route sign on right post
  rect(26, 8, 5, 5, "y"),
  box(25, 7, 7, 7, "k"),
  px(27, 10, "b"), px(29, 10, "b")
);

// 4. Sari-Sari / Sidewalk Stall (28x24)
sprite("prop_sari_stall", { w: 28, h: 24 },
  // Lower counter
  rect(2, 12, 24, 10, "N"),
  box(1, 11, 26, 12, "k"),
  rect(3, 13, 22, 3, "n"),
  // Display window & goods
  rect(4, 7, 20, 5, "d"),
  px(6, 9, "r"), px(9, 9, "y"), px(12, 9, "g"), px(15, 9, "c"), px(19, 9, "o"),
  // Striped awning
  rect(1, 2, 26, 6, "r"),
  box(0, 1, 28, 8, "k"),
  rect(4, 2, 4, 6, "w"), rect(12, 2, 4, 6, "w"), rect(20, 2, 4, 6, "w"),
  hline(1, 7, 26, "R")
);

// 5. Corner Street Sign (12x24)
sprite("prop_street_sign", { w: 12, h: 24 },
  rect(5, 7, 2, 16, "S"),
  box(4, 6, 4, 17, "k"),
  rect(1, 2, 10, 6, "G"),
  box(0, 1, 12, 8, "k"),
  hline(2, 4, 8, "w")
);

// 6. Traffic Cone (12x14)
sprite("prop_traffic_cone", { w: 12, h: 14 },
  rect(2, 10, 8, 3, "d"),
  box(1, 9, 10, 5, "k"),
  poly([5, 2, 7, 2, 9, 10, 3, 10], "o"),
  hline(4, 5, 4, "w"),
  hline(3, 8, 6, "w")
);

// 7. Rooftop Water Tank (20x20)
sprite("roof_water_tank", { w: 20, h: 20 },
  rect(4, 14, 2, 5, "S"), rect(14, 14, 2, 5, "S"),
  rect(3, 4, 14, 11, "s"),
  box(2, 3, 16, 13, "k"),
  hline(3, 4, 14, "w"),
  hline(3, 8, 14, "S"), hline(3, 12, 14, "S"),
  rect(6, 1, 8, 3, "S"),
  box(5, 0, 10, 4, "k")
);

// 8. Rooftop AC Unit (18x14)
sprite("roof_ac_unit", { w: 18, h: 14 },
  rect(1, 1, 16, 12, "s"),
  box(0, 0, 18, 14, "k"),
  hline(1, 1, 16, "w"),
  circ(6, 7, 4, "d"),
  circ(6, 7, 3, "S"),
  px(6, 7, "w"),
  rect(12, 3, 4, 8, "d"),
  hline(12, 5, 4, "S"), hline(12, 8, 4, "S")
);

// 9. Rooftop Antenna (14x24)
sprite("roof_antenna", { w: 14, h: 24 },
  rect(5, 19, 4, 4, "S"),
  box(4, 18, 6, 6, "k"),
  vline(6, 2, 17, "s"),
  vline(7, 2, 17, "S"),
  hline(2, 5, 10, "s"),
  hline(3, 9, 8, "s"),
  rect(6, 0, 2, 2, "r")
);

// 10. Rooftop Neon Sign (24x12)
sprite("roof_neon_sign", { w: 24, h: 12 },
  rect(1, 1, 22, 10, "d"),
  box(0, 0, 24, 12, "k"),
  box(2, 2, 20, 8, "c"),
  hline(4, 5, 6, "y"),
  hline(12, 5, 8, "p")
);

// 11. Hospital ER Red Cross Emblem (24x24)
sprite("roof_er_cross", { w: 24, h: 24 },
  rect(1, 1, 22, 22, "w"),
  box(0, 0, 24, 24, "k"),
  rect(9, 4, 6, 16, "r"),
  rect(4, 9, 16, 6, "r"),
  hline(9, 4, 6, "o"),
  hline(4, 9, 5, "o")
);

sheet("city_props_plus", ["prop_*", "roof_*"], { pad: 1 });
