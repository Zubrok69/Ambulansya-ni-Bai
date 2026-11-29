// Scenic Urban Park Tileset (32x32 tiles) for Ambulansya ni Bai

pal({
  k: "#10141c", // soft dark outline
  // Grass & foliage ramp
  d: "#224c28", // deep shadow green
  G: "#337338", // mid meadow green
  g: "#4fa346", // bright grass green
  l: "#79cc5c", // sunlit grass highlight
  // Stone plaza & brick border ramp
  s: "#7d7771", // stone shadow
  S: "#a89f96", // warm stone mid
  w: "#d9d0c5", // sunlit sandstone
  W: "#f2ece4", // top bevel highlight
  t: "#b85d3b", // terracotta brick accent
  T: "#853d24", // terracotta shadow
  // Water & lily pond ramp
  b: "#1d5478", // deep pond blue
  c: "#2e84a8", // mid turquoise
  C: "#5cc2d6", // water ripple / shallow
  L: "#b8f2ff", // water sparkle
  // Flowers & wood
  r: "#e04656", // red blossom
  p: "#ff7eb3", // pink lotus / flower
  y: "#ffd859", // yellow buttercup
  n: "#a67546", // wood mid
  N: "#6e4928", // wood dark
});

// 1. Lush Meadow Grass Variants (32x32)
sprite("park_grass_1", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "G"),
  // Grouped grass blade clusters (top-left lit, directional)
  (c) => {
    const tufts = [[4,6],[14,4],[24,9],[9,16],[20,14],[5,25],[17,24],[26,26]];
    for (const [x, y] of tufts) {
      c.hline(x, y, 3, "g");
      c.hline(x, y - 1, 2, "l");
      c.hline(x + 1, y + 1, 2, "d");
    }
  }
);

sprite("park_grass_2", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "G"),
  rect(2, 2, 12, 10, "g"),
  rect(18, 16, 11, 12, "g"),
  (c) => {
    const tufts = [[6,5],[22,7],[12,18],[24,22],[7,27],[16,11]];
    for (const [x, y] of tufts) {
      c.hline(x, y, 2, "l");
      c.hline(x, y + 1, 2, "d");
    }
  }
);

sprite("park_grass_flowers", { base: "park_grass_1" },
  // Wildflower clusters (yellow, pink, white)
  rect(7, 8, 2, 2, "y"), px(8, 7, "W"),
  rect(21, 11, 2, 2, "p"), px(22, 11, "y"),
  rect(12, 22, 2, 2, "W"), px(13, 22, "y"),
  rect(24, 24, 2, 2, "r"), px(25, 24, "y")
);

// 2. Warm Sandstone Park Plaza Pavers (32x32)
sprite("park_plaza_center", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "S"),
  // 16x16 paver grid with top-left bevels
  (c) => {
    for (let py = 0; py < 32; py += 16) {
      for (let px0 = 0; px0 < 32; px0 += 16) {
        c.rect(px0 + 1, py + 1, 14, 14, "w");
        c.hline(px0 + 1, py + 1, 14, "W");
        c.vline(px0 + 1, py + 1, 14, "W");
        c.hline(px0 + 1, py + 14, 14, "s");
        c.vline(px0 + 14, py + 1, 14, "s");
      }
    }
    // Center terracotta diamond inlay
    c.poly([16, 11, 21, 16, 16, 21, 11, 16], "t");
    c.px(16, 15, "y"); c.px(15, 16, "y");
  }
);

// Plaza edges with terracotta brick curb
sprite("park_plaza_edge_t", { base: "park_plaza_center" },
  rect(0, 0, 32, 4, "t"), hline(0, 0, 32, "k"), hline(0, 1, 32, "w"), hline(0, 4, 32, "T")
);
sprite("park_plaza_edge_b", { base: "park_plaza_center" },
  rect(0, 28, 32, 4, "t"), hline(0, 28, 32, "T"), hline(0, 31, 32, "k")
);
sprite("park_plaza_edge_l", { base: "park_plaza_center" },
  rect(0, 0, 4, 32, "t"), vline(0, 0, 32, "k"), vline(1, 0, 32, "w"), vline(4, 0, 32, "T")
);
sprite("park_plaza_edge_r", { base: "park_plaza_center" },
  rect(28, 0, 4, 32, "t"), vline(28, 0, 32, "T"), vline(31, 0, 32, "k")
);

// 3. Manicured Park Flowerbed Tile (32x32, top-left lit)
sprite("park_flowerbed", { base: "park_grass_1" },
  rect(3, 4, 26, 24, "N"),
  box(2, 3, 28, 26, "k"),
  rect(4, 5, 24, 22, "d"),
  rect(5, 6, 22, 20, "G"),
  rect(5, 6, 18, 12, "g"),
  hline(6, 7, 12, "l"),
  // Symmetric flower rows
  rect(7, 8, 4, 4, "r"), rect(8, 9, 2, 2, "y"),
  rect(14, 8, 4, 4, "p"), rect(15, 9, 2, 2, "W"),
  rect(21, 8, 4, 4, "r"), rect(22, 9, 2, 2, "y"),
  rect(7, 18, 4, 4, "y"), rect(8, 19, 2, 2, "t"),
  rect(14, 18, 4, 4, "r"), rect(15, 19, 2, 2, "W"),
  rect(21, 18, 4, 4, "p"), rect(22, 19, 2, 2, "y")
);

// 4. Shimmering Lily Pond (2x2 corner tiles, 32x32 each)
sprite("park_pond_tl", { base: "park_grass_1" },
  rect(6, 6, 26, 26, "S"),
  box(5, 5, 27, 27, "k"),
  rect(9, 9, 23, 23, "b"),
  rect(11, 11, 21, 21, "c"),
  hline(13, 14, 8, "C"), hline(16, 15, 5, "L"),
  // Lily pad
  circ(22, 22, 4, "G"), circ(21, 21, 2, "g"), rect(22, 21, 2, 2, "p")
);

sprite("park_pond_tr", { base: "park_grass_1" },
  rect(0, 6, 26, 26, "S"),
  box(0, 5, 27, 27, "k"),
  rect(0, 9, 23, 23, "b"),
  rect(0, 11, 21, 21, "c"),
  hline(6, 17, 9, "C"), hline(9, 18, 4, "L"),
  circ(12, 23, 3, "G"), hline(11, 22, 2, "g")
);

sprite("park_pond_bl", { base: "park_grass_1" },
  rect(6, 0, 26, 26, "S"),
  box(5, 0, 27, 27, "k"),
  rect(9, 0, 23, 23, "b"),
  rect(11, 0, 21, 21, "c"),
  hline(14, 10, 7, "C"), hline(15, 11, 4, "L"),
  circ(19, 14, 3, "G"), rect(19, 13, 2, 2, "W")
);

sprite("park_pond_br", { base: "park_grass_1" },
  rect(0, 0, 26, 26, "S"),
  box(0, 0, 27, 27, "k"),
  rect(0, 0, 23, 23, "b"),
  rect(0, 0, 21, 21, "c"),
  hline(5, 8, 8, "C"), hline(8, 9, 4, "L"),
  circ(14, 11, 4, "G"), circ(13, 10, 2, "g"), rect(14, 10, 2, 2, "p")
);

sheet("park_tileset", ["park_*"], { pad: 1 });
