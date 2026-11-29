// 32x32 Top-Down 3/4 RPG Urban Tileset
// Uniform 32x32 grid, crisp outlines, consistent top-left lighting, transparent background

pal({
  k: "#171921", // crisp dark ink outline
  // Asphalt ramp (dark -> light)
  a: "#2a2e38",
  A: "#373c4a",
  s: "#474e5e",
  S: "#5b6375",
  // Concrete / Sidewalk ramp (dark -> light)
  c: "#69645e",
  C: "#8b847b",
  p: "#ada59b",
  P: "#cfc7bc",
  // Road markings
  w: "#e3ded4",
  W: "#ffffff",
  y: "#d19c3d",
  Y: "#f5d06e",
  // Brick & wood ramp
  n: "#61392c",
  N: "#874f3b",
  m: "#ab6b52",
  M: "#cc8e72",
  // Glass & metal ramp
  t: "#1e3a47",
  T: "#2e576b",
  b: "#457d96",
  B: "#72aec7",
  // Steel / Pole ramp
  d: "#242833",
  D: "#383e4d",
  l: "#555e70",
  L: "#8892a6",
  // Signal / Hydrant / Awning colors
  r: "#7a2626",
  R: "#bf3b3b",
  o: "#eb6052",
  v: "#4e3369", // purple shop sign
  // Foliage & Bush ramp (rich emerald -> chartreuse, matching reference sheets)
  f: "#144a32",
  F: "#1e7540",
  g: "#33a348",
  G: "#62cf51",
  q: "#a3e85e",
  h: "#de9535",
  H: "#fae078",
});

ramps(
  "kaAsS",
  "kcCpP",
  "knNmM",
  "ktTbB",
  "kdDlL",
  "krRo",
  "kfFgGq",
  "khH",
  "kyY"
);

// ============================================================================
// 1. MODULAR ASPHALT ROAD PIECES (32x32)
// ============================================================================

sprite("_asphalt", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A"),
  // Subtle lane wear bands (top-left lit edge, clean asphalt)
  rect(0, 7, 32, 4, "a"),
  rect(0, 21, 32, 4, "a"),
  hline(3, 9, 8, "A"), hline(19, 9, 9, "A"),
  hline(6, 23, 10, "A"), hline(22, 23, 7, "A")
);

sprite("road_h", { w: 32, h: 32 },
  stamp("_asphalt", 0, 0),
  hline(0, 0, 32, "a"), hline(0, 31, 32, "a"),
  rect(2, 15, 10, 2, "w"), hline(2, 15, 10, "W"),
  rect(18, 15, 10, 2, "w"), hline(18, 15, 10, "W")
);

sprite("road_v", { base: "road_h", rot: 90 });

sprite("road_cross", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A")
);

sprite("road_t_s", { w: 32, h: 32 },
  stamp("_asphalt", 0, 0),
  hline(0, 0, 32, "a"),
  rect(2, 15, 8, 2, "w"), hline(2, 15, 8, "W"),
  rect(22, 15, 8, 2, "w"), hline(22, 15, 8, "W"),
  rect(15, 22, 2, 8, "w"), vline(15, 22, 8, "W")
);

sprite("road_t_n", { base: "road_t_s", rot: 180 });
sprite("road_t_e", { base: "road_t_s", rot: 270 });
sprite("road_t_w", { base: "road_t_s", rot: 90 });

sprite("road_turn_se", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A"),
  hline(0, 0, 32, "a"), vline(0, 0, 32, "a"),
  // Curved dashed centerline
  rect(25, 15, 5, 2, "W"),
  rect(19, 17, 4, 2, "w"),
  rect(17, 19, 2, 4, "w"),
  rect(15, 25, 2, 5, "W")
);

sprite("road_turn_sw", { base: "road_turn_se", flip: "x" });
sprite("road_turn_ne", { base: "road_turn_se", flip: "y" });
sprite("road_turn_nw", { base: "road_turn_se", flip: "xy" });

sprite("road_crosswalk_h", { w: 32, h: 32 },
  stamp("_asphalt", 0, 0),
  rect(5, 4, 18, 3, "w"), hline(5, 4, 18, "W"),
  rect(5, 10, 18, 3, "w"), hline(5, 10, 18, "W"),
  rect(5, 16, 18, 3, "w"), hline(5, 16, 18, "W"),
  rect(5, 22, 18, 3, "w"), hline(5, 22, 18, "W"),
  rect(5, 28, 18, 2, "w"),
  rect(27, 3, 2, 26, "w"), vline(27, 3, 26, "W")
);

sprite("road_crosswalk_v", { base: "road_crosswalk_h", rot: 90 });

// ============================================================================
// 1.5. PARKING LOT TILES (32x32)
// ============================================================================

sprite("parking_asphalt", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A")
);

sprite("parking_stall_v", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A"),
  // Crisp white vertical stall dividers (2 stalls per 32px tile)
  rect(0, 4, 2, 26, "W"),
  rect(15, 4, 2, 26, "W"),
  rect(30, 4, 2, 26, "W"),
  hline(0, 30, 32, "w")
);

sprite("parking_stall_h", { base: "parking_stall_v", rot: 90 });

// ============================================================================
// 2. CONCRETE SIDEWALK TILES WITH INNER & OUTER CURBS (32x32)
// ============================================================================

sprite("sidewalk_plain", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "p"),
  // 2x2 concrete slabs with top-left light bevel & mortar seams
  hline(0, 0, 15, "P"), vline(0, 0, 15, "P"),
  hline(16, 0, 16, "P"), vline(16, 0, 15, "P"),
  hline(0, 16, 15, "P"), vline(0, 16, 16, "P"),
  hline(16, 16, 16, "P"), vline(16, 16, 16, "P"),
  hline(0, 15, 32, "C"), vline(15, 0, 32, "C"),
  hline(0, 31, 32, "C"), vline(31, 0, 32, "C")
);

// Outer curb (road at bottom)
sprite("sidewalk_curb_b", { base: "sidewalk_plain" },
  hline(0, 26, 32, "P"),
  rect(0, 27, 32, 3, "p"),
  hline(0, 30, 32, "c"),
  hline(0, 31, 32, "k"),
  vline(7, 27, 4, "c"), vline(15, 27, 4, "c"), vline(23, 27, 4, "c")
);

sprite("sidewalk_curb_t", { base: "sidewalk_curb_b", flip: "y" });
sprite("sidewalk_curb_r", { base: "sidewalk_curb_b", rot: 270 });
sprite("sidewalk_curb_l", { base: "sidewalk_curb_b", rot: 90 });

// Outer corner curb (convex corner into road at bottom-right)
sprite("sidewalk_outer_br", { base: "sidewalk_plain" },
  hline(0, 26, 27, "P"), vline(26, 0, 27, "P"),
  rect(0, 27, 30, 3, "p"), rect(27, 0, 3, 30, "p"),
  hline(0, 30, 31, "c"), vline(30, 0, 31, "c"),
  hline(0, 31, 32, "k"), vline(31, 0, 32, "k")
);

sprite("sidewalk_outer_bl", { base: "sidewalk_outer_br", flip: "x" });

// Inner corner curb (concave corner at bottom-right)
sprite("sidewalk_inner_br", { base: "sidewalk_plain" },
  rect(26, 26, 6, 6, "c"),
  hline(26, 26, 6, "k"), vline(26, 26, 6, "k"),
  hline(27, 27, 5, "P"), vline(27, 27, 5, "P"),
  rect(28, 28, 4, 4, "p")
);

sprite("sidewalk_inner_bl", { base: "sidewalk_inner_br", flip: "x" });

// ============================================================================
// 2.5. VEGETATION / GRASS TILE (32x32)
// ============================================================================

// Seamless grass tile from user reference
sprite("grass_plain", { w: 32, h: 32 },
  image("c:/SFML/source projects/repos/Ambulansya ni Bai/Ambulansya ni Bai/Assets/Map/grass_plain_ref.png", 0, 0, { w: 32, h: 32, palette: false })
);

// 4 Distinct Lineless Organic Tree Designs (32x32, matching reference 1)
sprite("_leaf_d", ".f.\nfFf\n.F.");
sprite("_leaf_m", ".F.\nFgF\n.g.");
sprite("_leaf_l", ".g.\ngGq\n.G.");

// 1. Broad Leafy Oak (organic notched silhouette, chunky bark trunk)
sprite("tree_oak", { w: 32, h: 32 },
  ellipse(16, 28, 7, 2, "a"),
  // Chunky textured trunk + roots
  rect(13, 18, 5, 9, "n"), rect(14, 18, 2, 9, "N"),
  hline(11, 26, 9, "n"), hline(12, 26, 4, "N"),
  // Deep shadow leaf clusters
  circ(16, 13, 8, "f"), circ(9, 12, 4, "f"), circ(23, 12, 4, "f"),
  circ(11, 17, 3, "f"), circ(21, 16, 3, "f"),
  // Mid-tone & bright top-left leaf clusters
  circ(14, 11, 6, "F"), circ(8, 10, 3, "F"), circ(21, 10, 3, "F"),
  scatter("_leaf_d", 5, 4, 21, 15, 18, { on: "fF", clip: true, rflip: "xy" }),
  scatter("_leaf_m", 5, 3, 20, 13, 22, { on: "fFg", clip: true, rflip: "xy" }),
  circ(11, 7, 3, "g"), circ(16, 6, 3, "g"), circ(7, 9, 2, "g"),
  scatter("_leaf_l", 5, 3, 14, 9, 14, { on: "FgG", clip: true, rflip: "xy" }),
  hline(9, 4, 3, "q"), hline(6, 7, 2, "q"), hline(13, 4, 2, "q")
);

// 2. Asymmetric Wind-Swept Canopy Tree (like reference row 2/3)
sprite("tree_pine", { w: 32, h: 32 },
  ellipse(16, 28, 7, 2, "a"),
  rect(14, 19, 4, 8, "n"), rect(14, 19, 2, 8, "N"),
  hline(12, 26, 7, "n"),
  // Asymmetric crown leaning slightly left-to-right
  circ(13, 12, 6, "f"), circ(20, 13, 6, "f"), circ(16, 8, 5, "f"),
  circ(8, 13, 3, "f"), circ(24, 14, 3, "f"),
  circ(12, 10, 5, "F"), circ(19, 11, 4, "F"),
  scatter("_leaf_d", 5, 4, 22, 14, 16, { on: "fF", clip: true, rflip: "xy" }),
  scatter("_leaf_m", 5, 3, 20, 12, 20, { on: "fFg", clip: true, rflip: "xy" }),
  circ(10, 7, 3, "g"), circ(15, 6, 3, "g"),
  scatter("_leaf_l", 5, 3, 14, 9, 12, { on: "FgG", clip: true, rflip: "xy" }),
  hline(8, 5, 3, "q"), hline(13, 4, 2, "q")
);

// 3. Grey-Bark Slim Urban Tree (like reference bottom-center)
sprite("tree_palm", { w: 32, h: 32 },
  ellipse(16, 28, 6, 2, "a"),
  rect(14, 18, 4, 9, "c"), rect(14, 18, 2, 9, "p"),
  hline(12, 26, 7, "c"),
  circ(16, 11, 7, "f"), circ(10, 12, 4, "f"), circ(22, 12, 4, "f"),
  circ(14, 10, 5, "F"), circ(10, 10, 3, "F"),
  scatter("_leaf_d", 6, 4, 20, 14, 16, { on: "fF", clip: true, rflip: "xy" }),
  scatter("_leaf_m", 6, 3, 19, 12, 20, { on: "fFg", clip: true, rflip: "xy" }),
  circ(12, 7, 3, "g"), circ(17, 6, 2, "g"),
  scatter("_leaf_l", 6, 3, 13, 8, 12, { on: "FgG", clip: true, rflip: "xy" }),
  hline(10, 4, 3, "q"), hline(14, 3, 2, "q")
);

// 4. Compact Boulevard Sapling (like reference top-right)
sprite("tree_round_park", { w: 32, h: 32 },
  ellipse(16, 28, 6, 2, "a"),
  rect(13, 19, 4, 8, "n"), rect(13, 19, 2, 8, "N"),
  hline(12, 26, 6, "n"),
  circ(16, 13, 6, "f"), circ(11, 14, 4, "f"), circ(21, 14, 4, "f"),
  circ(14, 11, 5, "F"), circ(10, 12, 3, "F"),
  scatter("_leaf_m", 6, 5, 19, 12, 18, { on: "fFg", clip: true, rflip: "xy" }),
  circ(12, 9, 3, "g"), circ(9, 11, 2, "G"),
  scatter("_leaf_l", 6, 5, 12, 8, 12, { on: "FgG", clip: true, rflip: "xy" }),
  hline(10, 7, 3, "q"), hline(8, 9, 2, "q")
);

// 3 Bush Designs + Potted Bush Prop (32x32, rich leaf clusters + grounded contact shadows)
sprite("_bush_leaf_d", "f.\nfF");
sprite("_bush_leaf_m", "Fg\n.g");
sprite("_bush_leaf_l", "gG\nGq");

sprite("bush_round", { w: 32, h: 32 },
  // Grounded cast shadow (shifted bottom-right) + tight contact core
  ellipse(17, 26, 8, 3, "a"),
  ellipse(16, 25, 6, 2, "d"),
  // Deep shadow leaf clusters
  circ(16, 19, 6, "f"), circ(11, 20, 4, "f"), circ(21, 20, 4, "f"),
  circ(13, 15, 3, "f"), circ(19, 15, 3, "f"),
  // Mid leaf clusters with dark crevices between
  circ(14, 18, 4, "F"), circ(11, 18, 3, "F"), circ(19, 19, 3, "F"),
  hline(14, 19, 3, "f"), hline(11, 21, 3, "f"),
  scatter("_bush_leaf_d", 8, 13, 16, 12, 14, { on: "fF", clip: true, rflip: "xy" }),
  scatter("_bush_leaf_m", 8, 12, 15, 11, 18, { on: "fFg", clip: true, rflip: "xy" }),
  // Sunlit top-left leaf puffs
  circ(13, 15, 3, "g"), circ(17, 15, 2, "g"), circ(10, 17, 2, "g"),
  scatter("_bush_leaf_l", 8, 11, 11, 8, 12, { on: "FgG", clip: true }),
  hline(11, 13, 2, "q"), hline(14, 12, 2, "q"), hline(9, 15, 2, "q")
);

sprite("bush_wide", { w: 32, h: 32 },
  ellipse(17, 27, 13, 3, "a"),
  ellipse(16, 26, 11, 2, "d"),
  // Multi-lobed hedge base
  rect(4, 19, 24, 7, "f"),
  circ(7, 19, 5, "f"), circ(15, 17, 6, "f"), circ(24, 19, 5, "f"),
  // Mid clusters & shadow pockets
  circ(7, 18, 4, "F"), circ(14, 16, 5, "F"), circ(22, 18, 4, "F"),
  hline(10, 20, 3, "f"), hline(18, 21, 3, "f"),
  scatter("_bush_leaf_d", 4, 13, 24, 12, 18, { on: "fF", clip: true, rflip: "xy" }),
  scatter("_bush_leaf_m", 4, 12, 23, 11, 24, { on: "fFg", clip: true, rflip: "xy" }),
  // Top-left sunlit clusters
  circ(12, 14, 3, "g"), circ(6, 16, 2, "g"), circ(20, 16, 2, "g"),
  scatter("_bush_leaf_l", 4, 11, 18, 8, 14, { on: "FgG", clip: true, rflip: "xy" }),
  hline(11, 12, 3, "q"), hline(6, 14, 2, "q"), hline(15, 12, 2, "q")
);

sprite("bush_fern", { w: 32, h: 32 },
  ellipse(17, 27, 11, 2, "a"),
  ellipse(16, 26, 8, 2, "d"),
  // Layered radiating fern fronds
  poly([16, 25, 3, 20, 9, 17, 16, 22], "f"),
  poly([16, 25, 29, 20, 23, 17, 16, 22], "f"),
  poly([16, 25, 6, 13, 11, 13, 16, 21], "F"),
  poly([16, 25, 26, 13, 21, 13, 16, 21], "F"),
  poly([16, 24, 11, 9, 16, 8, 21, 13], "g"),
  // Frond highlights & veins
  line(5, 19, 13, 22, "g"), line(8, 14, 14, 20, "G"),
  line(13, 10, 15, 18, "G"), line(14, 9, 15, 14, "q"),
  line(24, 19, 18, 22, "F"), line(22, 14, 17, 20, "g"),
  hline(4, 19, 2, "G"), hline(7, 13, 2, "q")
);

// Smaller Potted Bush / Flower Pot Prop (32x32, compact terracotta pot)
sprite("bush_pot", { w: 32, h: 32 },
  ellipse(16, 28, 5, 2, "a"),
  ellipse(16, 27, 3, 1, "d"),
  // Compact terracotta pot body
  poly([12, 21, 20, 21, 19, 27, 13, 27], "R"),
  poly([12, 21, 15, 21, 15, 27, 13, 27], "o"),
  poly([17, 21, 20, 21, 19, 27, 17, 27], "r"),
  // Pot rim
  rect(11, 19, 10, 2, "o"),
  hline(11, 19, 7, "M"),
  rect(18, 19, 3, 2, "R"),
  box(11, 19, 10, 2, "k"),
  line(12, 21, 13, 27, "k"),
  line(20, 21, 19, 27, "k"),
  hline(13, 27, 6, "k"),
  // Compact bush foliage inside pot
  circ(16, 16, 4, "f"), circ(13, 17, 3, "f"), circ(19, 17, 3, "f"),
  circ(15, 15, 3, "F"), circ(13, 16, 2, "F"),
  circ(14, 14, 2, "g"),
  px(13, 13, "q"), px(14, 13, "q"),
  // Tiny blossom accents
  px(13, 15, "Y"), px(17, 16, "H"), px(16, 14, "o")
);

// Rectangular Planter Box / Flowerpot (32x32, brick/terracotta trough + manicured hedge)
sprite("bush_planter", { w: 32, h: 32 },
  ellipse(17, 28, 11, 2, "a"),
  ellipse(16, 27, 9, 1, "d"),
  // Rectangular planter trough
  rect(6, 21, 20, 6, "R"),
  rect(6, 21, 5, 6, "o"),
  rect(22, 21, 4, 6, "r"),
  // Top rim
  rect(5, 19, 22, 2, "o"),
  hline(5, 19, 16, "M"),
  rect(21, 19, 6, 2, "R"),
  box(5, 19, 22, 2, "k"),
  box(6, 21, 20, 6, "k"),
  // Manicured hedge & flowers inside rectangular planter
  rect(7, 14, 18, 5, "f"),
  circ(10, 15, 3, "f"), circ(16, 14, 4, "f"), circ(22, 15, 3, "f"),
  circ(10, 14, 2, "F"), circ(15, 13, 3, "F"), circ(21, 14, 2, "F"),
  scatter("_bush_leaf_m", 7, 11, 18, 7, 14, { on: "fFg", clip: true, rflip: "xy" }),
  circ(14, 12, 2, "g"), circ(9, 13, 2, "g"),
  hline(13, 11, 2, "q"), hline(8, 12, 2, "q"),
  // Blossom accents along the planter
  px(10, 14, "Y"), px(16, 13, "H"), px(21, 14, "o")
);

sprite("rail_track_h", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "n"),
  // Gravel ballast bed
  rect(0, 4, 32, 24, "c"),
  // Wooden railroad ties
  (c) => {
    for (let x = 1; x < 32; x += 4) {
      c.rect(x, 6, 2, 20, "N");
      c.hline(x, 6, 2, "M");
    }
  },
  // Twin steel rails
  hline(0, 9, 32, "L"), hline(0, 10, 32, "d"),
  hline(0, 21, 32, "L"), hline(0, 22, 32, "d")
);

// ============================================================================
// 2.6. PARK PLAZA, FOUNTAIN & ORNATE PARK PROPS
// ============================================================================

// Warm cobblestone / flagstone park plaza tile (32x32)
sprite("park_plaza", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "M"),
  (c) => {
    for (let y = 0; y < 32; y += 8) {
      c.hline(0, y + 7, 32, "N");
      c.hline(0, y, 32, "P");
      const off = (y % 16 === 0) ? 4 : 0;
      for (let x = off; x < 32; x += 8) {
        c.vline(x, y, 7, "N");
        if (x + 1 < 32) c.vline(x + 1, y + 1, 6, "P");
      }
    }
  }
);

// Stone Park Fountain with Blue Water & Jet (64x64)
sprite("park_fountain", { w: 64, h: 64 },
  // Ground cast shadow
  ellipse(34, 37, 25, 22, "a"),
  // Outer stone basin rim
  circ(32, 32, 24, "p"),
  ring(32, 32, 24, "k"),
  circ(32, 32, 21, "C"),
  ring(32, 32, 21, "P"),
  // Water pool
  circ(32, 32, 18, "b"),
  circ(30, 30, 14, "B"),
  ring(32, 32, 18, "t"),
  // Water ripples
  ring(32, 32, 11, "W"),
  ring(32, 32, 7, "B"),
  // Central stone tier & water jet
  circ(32, 32, 5, "p"), ring(32, 32, 5, "k"),
  rect(30, 16, 4, 16, "B"),
  vline(31, 14, 18, "W"),
  circ(32, 14, 3, "W")
);

// Ornate Park Lamp Post (32x32)
sprite("_park_lamp_inner", { w: 14, h: 28, outline: "k" },
  rect(4, 24, 6, 4, "d"), hline(5, 24, 4, "l"),
  rect(6, 8, 2, 16, "D"), vline(6, 8, 16, "l"),
  // Crossbar & twin glowing globes
  hline(2, 7, 10, "D"),
  rect(1, 3, 4, 4, "H"), hline(2, 4, 2, "W"),
  rect(9, 3, 4, 4, "H"), hline(10, 4, 2, "W"),
  rect(5, 1, 4, 4, "H"), hline(6, 2, 2, "W")
);

sprite("park_lamp", { w: 32, h: 32 },
  ellipse(16, 28, 5, 2, "a"),
  stamp("_park_lamp_inner", 9, 1)
);

// Carved Stone Park Pedestal (32x32)
sprite("park_pedestal", { w: 32, h: 32 },
  ellipse(17, 27, 8, 3, "a"),
  rect(9, 22, 14, 5, "C"), box(9, 22, 14, 5, "k"), hline(10, 22, 12, "P"),
  rect(11, 12, 10, 10, "p"), box(11, 12, 10, 10, "k"), vline(12, 13, 8, "P"),
  rect(9, 9, 14, 4, "p"), box(9, 9, 14, 4, "k"), hline(10, 9, 12, "P")
);

// ============================================================================
// 3. MODULAR BRICK & GLASS STOREFRONT WALLS + FLAT ROOFTOPS (32x32)
// ============================================================================

sprite("wall_brick_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "N"),
  // Staggered brick courses
  (c) => {
    for (let y = 3; y < 31; y += 4) {
      c.hline(0, y, 32, "n");
      const off = (y % 8 === 3) ? 3 : 0;
      for (let x = off; x < 31; x += 6) {
        c.vline(x, y - 3, 3, "n");
        if ((x + y) % 10 === 0 && x + 3 < 31) c.hline(x + 1, y - 2, 3, "m");
      }
    }
  },
  hline(0, 0, 32, "m"), hline(0, 31, 32, "k"),
  // Framed windows with glass reflection & stone sills
  rect(4, 4, 8, 9, "t"), line(5, 9, 9, 5, "b"), box(4, 4, 8, 9, "k"), hline(3, 13, 10, "P"),
  rect(20, 4, 8, 9, "t"), line(21, 9, 25, 5, "b"), box(20, 4, 8, 9, "k"), hline(19, 13, 10, "P"),
  rect(4, 18, 8, 9, "h"), rect(5, 19, 4, 4, "H"), box(4, 18, 8, 9, "k"), hline(3, 27, 10, "P"),
  rect(20, 18, 8, 9, "t"), line(21, 23, 25, 19, "b"), box(20, 18, 8, 9, "k"), hline(19, 27, 10, "P")
);

sprite("wall_brick_shop", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "m"),
  hline(0, 0, 32, "M"),
  // Lit shop sign
  rect(4, 2, 24, 3, "d"), hline(6, 3, 20, "H"),
  // Pleated striped awning
  (c) => {
    for (let x = 0; x < 32; x += 4) {
      c.rect(x, 6, 2, 7, "R"); c.hline(x, 6, 2, "o");
      c.rect(x + 2, 6, 2, 7, "w"); c.hline(x + 2, 6, 2, "W");
    }
  },
  hline(0, 13, 32, "r"), hline(0, 14, 32, "n"),
  // Door & lit display window
  rect(4, 16, 10, 15, "T"), line(5, 25, 11, 19, "B"), box(4, 16, 10, 15, "k"),
  rect(18, 16, 10, 10, "h"), rect(19, 17, 8, 4, "H"), box(18, 16, 10, 10, "k"),
  rect(18, 27, 10, 4, "C"), hline(18, 27, 10, "p"),
  hline(0, 31, 32, "k")
);

sprite("wall_glass_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "T"),
  rect(0, 13, 32, 3, "t"), hline(0, 13, 32, "d"),
  rect(0, 29, 32, 3, "t"), hline(0, 29, 32, "d"),
  rect(18, 18, 5, 3, "h"),
  line(2, 7, 7, 2, "b"), line(3, 7, 7, 3, "B"),
  line(9, 15, 22, 2, "b"), line(10, 15, 23, 2, "B"),
  line(16, 23, 30, 9, "b"), line(17, 23, 30, 10, "B"),
  (c) => {
    for (let x = 0; x < 32; x += 8) {
      c.vline(x, 0, 32, "d");
      if (x + 1 < 32) c.vline(x + 1, 0, 32, "l");
    }
    for (let y = 0; y < 32; y += 8) {
      c.hline(0, y, 32, "d");
      if (y + 1 < 32) c.hline(0, y + 1, 32, "b");
    }
  },
  hline(0, 31, 32, "k")
);

sprite("wall_glass_shop", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "T"),
  // Upper transom windows
  rect(2, 2, 28, 8, "b"), box(2, 2, 28, 8, "d"),
  vline(10, 2, 8, "d"), vline(21, 2, 8, "d"),
  // Entrance canopy
  rect(2, 11, 28, 3, "L"), hline(2, 11, 28, "W"), box(2, 11, 28, 3, "k"),
  rect(3, 14, 26, 2, "d"),
  // Double glass entrance doors with warm lobby glow
  rect(7, 16, 18, 15, "h"), rect(8, 17, 16, 8, "H"),
  vline(16, 16, 15, "k"),
  box(7, 16, 18, 15, "k"),
  hline(0, 31, 32, "k")
);

sprite("roof_flat", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "C"),
  box(0, 0, 32, 32, "k"),
  hline(1, 1, 30, "P"), vline(1, 1, 30, "P"),
  hline(1, 30, 30, "p"), vline(30, 1, 30, "p"),
  rect(2, 2, 28, 2, "c"), rect(2, 2, 2, 28, "c"),
  hline(2, 16, 28, "c"), vline(16, 2, 28, "c"),
  // Roof hatch
  rect(7, 7, 8, 8, "c"), rect(6, 6, 8, 8, "l"), box(6, 6, 8, 8, "d"), hline(7, 7, 6, "L")
);

sprite("roof_flat_ac", { base: "roof_flat" },
  // Detailed rooftop HVAC unit
  rect(17, 7, 10, 10, "c"),
  rect(16, 6, 10, 10, "L"), box(16, 6, 10, 10, "k"),
  hline(17, 7, 8, "P"),
  circ(21, 11, 3, "d"), px(21, 11, "l"),
  // Exhaust pipe
  rect(19, 20, 6, 4, "l"), box(19, 20, 6, 4, "k")
);

// Concrete Office / Apartment
sprite("wall_concrete_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "C"),
  vline(15, 0, 32, "P"), vline(16, 0, 32, "c"),
  hline(0, 0, 32, "P"),
  hline(0, 15, 32, "c"), hline(0, 16, 32, "P"),
  hline(0, 31, 32, "k"),
  rect(4, 4, 9, 8, "t"), box(4, 4, 9, 8, "d"), line(5, 9, 9, 5, "b"), hline(4, 12, 9, "P"),
  rect(19, 4, 9, 8, "t"), box(19, 4, 9, 8, "d"), line(20, 9, 24, 5, "b"), hline(19, 12, 9, "P"),
  rect(4, 20, 9, 8, "t"), box(4, 20, 9, 8, "d"), line(5, 25, 9, 21, "b"), hline(4, 28, 9, "P"),
  rect(19, 20, 9, 8, "T"), box(19, 20, 9, 8, "d"), line(20, 25, 24, 21, "B"), hline(19, 28, 9, "P")
);

sprite("wall_concrete_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "C"),
  hline(0, 0, 32, "P"),
  // Stone columns
  rect(1, 2, 4, 29, "p"), vline(1, 2, 29, "P"), vline(5, 2, 29, "c"),
  rect(27, 2, 4, 29, "p"), vline(27, 2, 29, "P"), vline(31, 2, 29, "c"),
  // Awning & warm lobby doors
  rect(6, 8, 20, 4, "n"), hline(6, 8, 20, "M"), box(6, 8, 20, 4, "k"),
  rect(8, 13, 16, 18, "h"), rect(9, 14, 14, 9, "H"),
  vline(16, 13, 18, "k"), box(8, 13, 16, 18, "k"),
  hline(0, 31, 32, "k")
);

// Dark Slate Office & Night Shop
sprite("wall_dark_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "D"),
  vline(11, 0, 32, "d"), vline(12, 0, 32, "l"),
  vline(20, 0, 32, "d"), vline(21, 0, 32, "l"),
  hline(0, 0, 32, "l"),
  hline(0, 15, 32, "d"), hline(0, 16, 32, "l"),
  hline(0, 31, 32, "k"),
  rect(4, 3, 6, 9, "t"), box(4, 3, 6, 9, "l"), hline(4, 12, 6, "L"),
  rect(13, 3, 6, 9, "h"), rect(14, 4, 4, 4, "H"), box(13, 3, 6, 9, "l"), hline(13, 12, 6, "L"),
  rect(22, 3, 6, 9, "t"), box(22, 3, 6, 9, "l"), hline(22, 12, 6, "L"),
  rect(4, 19, 6, 9, "h"), rect(5, 20, 4, 4, "H"), box(4, 19, 6, 9, "l"), hline(4, 28, 6, "L"),
  rect(13, 19, 6, 9, "t"), box(13, 19, 6, 9, "l"), hline(13, 28, 6, "L"),
  rect(22, 19, 6, 9, "t"), box(22, 19, 6, 9, "l"), hline(22, 28, 6, "L")
);

sprite("wall_dark_shop", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "D"),
  hline(0, 0, 32, "l"),
  // Neon sign
  rect(4, 3, 24, 5, "d"), box(4, 3, 24, 5, "b"), hline(6, 5, 12, "B"), hline(20, 5, 6, "o"),
  // Roll-up shutter & side door
  rect(4, 12, 16, 19, "l"), box(4, 12, 16, 19, "k"),
  (c) => { for (let y = 15; y < 30; y += 3) c.hline(5, y, 14, "d"); },
  rect(22, 14, 7, 17, "T"), box(22, 14, 7, 17, "k"),
  hline(0, 31, 32, "k")
);

// Hospital / Clinic Facade & ER Entrance
sprite("wall_hospital_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "w"),
  hline(0, 0, 32, "W"),
  hline(0, 15, 32, "p"), hline(0, 16, 32, "W"),
  hline(0, 31, 32, "k"),
  rect(3, 4, 26, 8, "b"), box(3, 4, 26, 8, "d"),
  vline(11, 4, 8, "d"), vline(20, 4, 8, "d"),
  line(5, 10, 9, 6, "B"), line(14, 10, 18, 6, "B"),
  rect(3, 19, 26, 8, "b"), box(3, 19, 26, 8, "d"),
  vline(11, 19, 8, "d"), vline(20, 19, 8, "d"),
  line(22, 25, 26, 21, "B")
);

sprite("wall_hospital_er", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "w"),
  hline(0, 0, 32, "W"),
  // Red cross emblem
  rect(14, 2, 4, 8, "R"),
  rect(12, 4, 8, 4, "R"),
  // ER canopy & wide bay doors
  rect(2, 11, 28, 3, "R"), hline(2, 11, 28, "o"), box(2, 11, 28, 3, "k"),
  rect(5, 15, 22, 16, "T"), box(5, 15, 22, 16, "k"),
  vline(16, 15, 16, "k"),
  line(7, 26, 13, 20, "B"), line(19, 26, 25, 20, "B"),
  hline(0, 31, 32, "k")
);

// Additional Roofs (pitched shingles, helipad, solar panels)
sprite("roof_shingle_red", { w: 32, h: 32 },
  rect(0, 0, 15, 32, "R"),
  rect(17, 0, 15, 32, "r"),
  (c) => {
    for (let y = 0; y < 28; y += 4) {
      c.hline(0, y, 15, "o"); c.hline(0, y + 3, 15, "r");
      c.hline(17, y, 15, "R"); c.hline(17, y + 3, 15, "k");
      const off = (y % 8 === 0) ? 2 : 0;
      for (let x = off; x < 14; x += 4) c.vline(x, y + 1, 2, "r");
      for (let x = 18 + off; x < 31; x += 4) c.vline(x, y + 1, 2, "k");
    }
  },
  rect(14, 0, 4, 32, "o"), vline(17, 0, 32, "r"),
  hline(0, 29, 32, "k"), rect(0, 30, 32, 2, "d")
);

sprite("roof_shingle_blue", { base: "roof_shingle_red", swap: { r: "t", R: "T", o: "b" } });

sprite("roof_helipad", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A"),
  box(0, 0, 32, 32, "k"),
  hline(1, 1, 30, "P"), vline(1, 1, 30, "P"),
  hline(1, 30, 30, "C"), vline(30, 1, 30, "C"),
  ring(16, 16, 11, "Y"),
  rect(11, 10, 2, 12, "W"),
  rect(19, 10, 2, 12, "W"),
  rect(13, 15, 6, 2, "W"),
  rect(3, 3, 2, 2, "o"), rect(27, 3, 2, 2, "o"),
  rect(3, 27, 2, 2, "o"), rect(27, 27, 2, 2, "o")
);

sprite("roof_solar", { base: "roof_flat" },
  rect(5, 5, 22, 10, "t"), box(5, 5, 22, 10, "L"),
  vline(12, 5, 10, "L"), vline(19, 5, 10, "L"),
  hline(5, 10, 22, "b"),
  rect(5, 17, 22, 10, "t"), box(5, 17, 22, 10, "L"),
  vline(12, 17, 10, "L"), vline(19, 17, 10, "L"),
  hline(5, 22, 22, "b")
);

// ============================================================================
// 3.5. ADDITIONAL SHOP / TOWNHOUSE BUILDINGS (From Reference)
// ============================================================================

// 1. Cream/Sandstone Shop with Red Brick Base & Purple Sign
sprite("wall_sand_shop", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "M"),
  // Red brick dado base
  rect(0, 27, 32, 4, "R"), hline(0, 27, 32, "o"),
  hline(0, 31, 32, "k"),
  // Left & right display windows with diagonal reflections
  rect(2, 14, 9, 12, "d"), box(2, 14, 9, 12, "k"), line(3, 22, 8, 16, "l"),
  rect(21, 14, 9, 12, "d"), box(21, 14, 9, 12, "k"), line(22, 22, 27, 16, "l"),
  // Center glass door with flyer note
  rect(12, 14, 8, 17, "D"), box(12, 14, 8, 17, "k"),
  rect(14, 17, 4, 5, "P"),
  // Purple shop signboard
  rect(5, 3, 22, 8, "v"), box(5, 3, 22, 8, "k"), hline(6, 4, 20, "L")
);

sprite("wall_sand_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "M"),
  // Sandstone block courses
  (c) => {
    for (let y = 7; y < 30; y += 8) c.hline(0, y, 32, "m");
  },
  // Red brick trim ledge at bottom
  rect(0, 28, 32, 3, "R"), hline(0, 28, 32, "o"), hline(0, 31, 32, "k"),
  // Tall dark-framed windows
  rect(4, 6, 7, 14, "d"), box(4, 6, 7, 14, "k"), line(5, 14, 9, 8, "l"),
  rect(21, 6, 7, 14, "d"), box(21, 6, 7, 14, "k"), line(22, 14, 26, 8, "l")
);

sprite("roof_terracotta_ac", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "m"),
  // Terracotta parapet rim
  box(0, 0, 32, 32, "k"),
  rect(1, 1, 30, 3, "R"), hline(1, 1, 30, "o"),
  rect(1, 28, 30, 3, "R"), hline(1, 28, 30, "o"),
  rect(1, 1, 3, 30, "R"), rect(28, 1, 3, 30, "R"),
  // Rusty HVAC unit + red pipe + cardboard box
  rect(5, 5, 11, 8, "N"), box(5, 5, 11, 8, "k"), rect(10, 6, 5, 6, "L"),
  hline(16, 8, 5, "R"), vline(21, 4, 5, "R"),
  rect(6, 19, 6, 5, "y"), box(6, 19, 6, 5, "k"), hline(7, 20, 4, "Y"),
  rect(20, 18, 6, 6, "l"), box(20, 18, 6, 6, "k")
);

// 2. Warm Brick Cafe with Yellow-White Striped Awning
sprite("wall_cafe_shop", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "N"),
  (c) => { for (let y = 3; y < 27; y += 4) c.hline(0, y, 32, "n"); },
  // Dark stone base dado
  rect(0, 27, 32, 4, "D"), hline(0, 27, 32, "l"), hline(0, 31, 32, "k"),
  // Yellow & white striped awning on left
  (c) => {
    for (let x = 2; x < 18; x += 4) {
      c.rect(x, 8, 2, 6, "Y"); c.hline(x, 8, 2, "H");
      c.rect(x + 2, 8, 2, 6, "w"); c.hline(x + 2, 8, 2, "W");
    }
  },
  hline(2, 14, 16, "y"),
  // Wide display window under awning
  rect(3, 15, 14, 11, "d"), box(3, 15, 14, 11, "k"), line(5, 22, 10, 17, "l"),
  // Wooden door & tan sign on right
  rect(21, 13, 8, 18, "n"), box(21, 13, 8, 18, "k"), rect(23, 16, 4, 7, "d"),
  rect(20, 3, 10, 5, "M"), box(20, 3, 10, 5, "k")
);

sprite("wall_cafe_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "N"),
  (c) => {
    for (let y = 3; y < 31; y += 4) {
      c.hline(0, y, 32, "n");
      const off = (y % 8 === 3) ? 3 : 0;
      for (let x = off; x < 31; x += 6) c.vline(x, y - 3, 3, "n");
    }
  },
  hline(0, 31, 32, "k"),
  rect(5, 6, 7, 12, "d"), box(5, 6, 7, 12, "k"), line(6, 13, 9, 9, "l"),
  rect(20, 6, 7, 12, "d"), box(20, 6, 7, 12, "k"), line(21, 13, 24, 9, "l")
);

sprite("roof_brown_crate", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "n"),
  box(0, 0, 32, 32, "k"),
  rect(1, 1, 30, 3, "D"), hline(1, 1, 30, "l"),
  rect(1, 28, 30, 3, "D"), hline(1, 28, 30, "l"),
  rect(1, 1, 3, 30, "D"), rect(28, 1, 3, 30, "D"),
  // Cardboard crates & roof hatch
  rect(6, 6, 6, 5, "y"), box(6, 6, 6, 5, "k"), hline(7, 7, 4, "Y"),
  rect(11, 8, 5, 5, "y"), box(11, 8, 5, 5, "k"),
  rect(19, 19, 7, 6, "l"), box(19, 19, 7, 6, "k"), hline(20, 20, 5, "L")
);

// 3. Green-Shingled Bodega with Green-White Awning & Light Stone Parapet
sprite("wall_bodega_shop", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "D"),
  hline(0, 31, 32, "k"),
  // Wooden door on left + transom
  rect(3, 12, 9, 19, "N"), box(3, 12, 9, 19, "k"),
  rect(5, 14, 5, 3, "l"),
  rect(3, 5, 9, 4, "d"), box(3, 5, 9, 4, "l"),
  // Green & white striped awning on right
  (c) => {
    for (let x = 15; x < 30; x += 4) {
      c.rect(x, 8, 2, 6, "F"); c.hline(x, 8, 2, "g");
      c.rect(x + 2, 8, 2, 6, "w"); c.hline(x + 2, 8, 2, "W");
    }
  },
  hline(15, 14, 15, "f"),
  // Framed window under awning
  rect(16, 15, 12, 11, "l"), box(16, 15, 12, 11, "k"), rect(18, 17, 8, 7, "d")
);

sprite("wall_bodega_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "F"),
  (c) => {
    for (let y = 3; y < 27; y += 4) {
      c.hline(0, y, 32, "f");
      c.hline(0, y - 2, 32, "g");
    }
  },
  // White stone cornice at bottom
  rect(0, 27, 32, 4, "p"), hline(0, 27, 32, "P"), hline(0, 31, 32, "k")
);

sprite("roof_slate_crate", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "D"),
  box(0, 0, 32, 32, "k"),
  rect(1, 1, 30, 3, "p"), hline(1, 1, 30, "P"),
  rect(1, 28, 30, 3, "p"), hline(1, 28, 30, "P"),
  rect(1, 1, 3, 30, "p"), rect(28, 1, 3, 30, "p"),
  rect(6, 6, 6, 5, "y"), box(6, 6, 6, 5, "k"), hline(7, 7, 4, "Y"),
  rect(20, 6, 6, 5, "l"), box(20, 6, 6, 5, "k"),
  rect(19, 19, 7, 6, "l"), box(19, 19, 7, 6, "k"), hline(20, 20, 5, "L")
);

// ============================================================================
// 4. STREET PROPS (32x32, crisp outlines, top-left lighting, transparent bg)
// ============================================================================

sprite("_prop_lamp", { w: 12, h: 28, outline: "k" },
  rect(2, 24, 6, 4, "D"), hline(3, 24, 4, "L"),
  rect(4, 4, 2, 20, "L"), vline(5, 4, 20, "l"),
  rect(4, 2, 8, 2, "L"), hline(4, 2, 8, "P"),
  rect(8, 4, 4, 3, "H"), hline(9, 5, 2, "W")
);

sprite("prop_streetlight", { w: 32, h: 32 },
  ellipse(16, 28, 5, 2, "a"),
  stamp("_prop_lamp", 9, 1)
);

sprite("_prop_signal", { w: 10, h: 27, outline: "k" },
  rect(2, 24, 6, 3, "D"), hline(3, 24, 4, "L"),
  rect(4, 12, 2, 12, "L"),
  rect(1, 1, 8, 12, "d"), hline(2, 1, 6, "l"),
  rect(3, 3, 4, 2, "o"),
  rect(3, 6, 4, 2, "Y"),
  rect(3, 9, 4, 2, "G")
);

sprite("prop_traffic_light", { w: 32, h: 32 },
  ellipse(16, 28, 5, 2, "a"),
  stamp("_prop_signal", 10, 2)
);

sprite("_prop_hydrant_inner", { w: 10, h: 14, outline: "k" },
  rect(1, 12, 8, 2, "r"), hline(2, 12, 6, "R"),
  rect(2, 5, 6, 7, "R"), vline(2, 5, 7, "o"),
  rect(0, 6, 2, 3, "L"), rect(8, 6, 2, 3, "l"),
  rect(1, 3, 8, 2, "o"),
  rect(3, 1, 4, 2, "L")
);

sprite("prop_hydrant", { w: 32, h: 32 },
  ellipse(16, 27, 5, 2, "a"),
  stamp("_prop_hydrant_inner", 10, 12)
);

sprite("_prop_bench_inner", { w: 22, h: 12, outline: "k" },
  rect(0, 0, 22, 4, "N"), hline(0, 0, 22, "M"),
  rect(0, 5, 22, 4, "n"), hline(0, 5, 22, "N"),
  rect(2, 9, 2, 3, "d"), rect(18, 9, 2, 3, "d")
);

sprite("prop_bench", { w: 32, h: 32 },
  ellipse(16, 25, 11, 2, "a"),
  stamp("_prop_bench_inner", 4, 13)
);

sprite("_prop_trash_inner", { w: 12, h: 15, outline: "k" },
  rect(1, 3, 10, 12, "D"), vline(2, 4, 10, "l"),
  rect(0, 1, 12, 3, "L"), hline(1, 1, 10, "P"),
  rect(3, 0, 6, 1, "l"),
  vline(4, 6, 6, "d"), vline(7, 6, 6, "d")
);

sprite("prop_trash_can", { w: 32, h: 32 },
  ellipse(16, 26, 6, 2, "a"),
  stamp("_prop_trash_inner", 9, 10)
);

// Pedestrian Overpass Bridge (96x32: spans 2-tile vertical avenue, stairs on left & right sidewalks)
sprite("overpass_bridge", { w: 96, h: 32, outline: "k" },
  // Cast shadow on road beneath bridge
  rect(20, 20, 56, 8, "a"),
  // Support pillars on sidewalk edges
  rect(18, 16, 5, 13, "c"), vline(18, 16, 13, "P"),
  rect(73, 16, 5, 13, "c"), vline(73, 16, 13, "P"),
  // Left stairs descending to sidewalk
  poly([2, 27, 16, 10, 18, 10, 18, 18, 6, 29, 2, 29], "C"),
  hline(3, 27, 4, "P"), hline(6, 24, 4, "P"), hline(9, 21, 4, "P"), hline(12, 18, 4, "P"),
  // Right stairs descending to sidewalk
  poly([94, 27, 80, 10, 78, 10, 78, 18, 90, 29, 94, 29], "C"),
  hline(89, 27, 4, "P"), hline(86, 24, 4, "P"), hline(83, 21, 4, "P"), hline(80, 18, 4, "P"),
  // Main bridge deck
  rect(16, 8, 64, 10, "p"),
  hline(16, 8, 64, "P"),
  rect(16, 15, 64, 3, "c"),
  // Top & bottom safety railings
  hline(16, 5, 64, "L"),
  hline(16, 6, 64, "d"),
  (c) => {
    for (let x = 18; x < 79; x += 6) c.vline(x, 6, 3, "L");
  },
  line(2, 23, 16, 5, "L"),
  line(94, 23, 80, 5, "L")
);

// Sideways (North-South) Pedestrian Overpass (32x128: spans 2-tile horizontal road, stairs on top & bottom sidewalks)
sprite("overpass_bridge_v", { w: 32, h: 128 },
  // Top stairs on north sidewalk (y = 4..28)
  rect(8, 4, 16, 24, "C"),
  box(8, 4, 16, 24, "k"),
  (c) => {
    for (let y = 7; y < 27; y += 4) c.hline(9, y, 14, "P");
  },
  vline(7, 4, 24, "L"), vline(24, 4, 24, "L"),
  // Elevated walkway deck over the 2-tile road (y = 28..100)
  rect(24, 32, 4, 64, "a"), // cast shadow to the right on the road
  rect(7, 28, 18, 72, "p"),
  box(7, 28, 18, 72, "k"),
  // Left & right safety railings + posts
  rect(7, 28, 2, 72, "L"),
  rect(23, 28, 2, 72, "L"),
  (c) => {
    for (let y = 32; y < 98; y += 8) {
      c.hline(9, y, 14, "C");
      c.rect(7, y, 2, 2, "d");
      c.rect(23, y, 2, 2, "d");
    }
  },
  // Bottom stairs on south sidewalk (y = 100..124)
  rect(8, 100, 16, 24, "C"),
  box(8, 100, 16, 24, "k"),
  (c) => {
    for (let y = 103; y < 123; y += 4) c.hline(9, y, 14, "P");
  },
  vline(7, 100, 24, "L"), vline(24, 100, 24, "L")
);

// ============================================================================
// 8. SKYSCRAPER FACADES & TEXTURED ROOFS (32x32)
// ============================================================================

// 1. Steel-Blue Curtain-Wall Skyscraper
sprite("wall_sky_steel_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "D"),
  rect(0, 0, 4, 32, "d"), vline(0, 0, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let y = 0; y < 32; y += 8) {
      c.hline(1, y, 30, "a");
      c.hline(4, y + 1, 27, "l");
      for (let x = 4; x < 30; x += 5) {
        c.rect(x, y + 2, 4, 5, "T");
        c.vline(x, y + 2, 5, "t");
        c.px(x + 1, y + 3, "b");
        c.vline(x + 4, y + 1, 7, "d");
      }
    }
  },
  // Diagonal glass sheen & scattered lit office windows
  line(6, 18, 22, 2, "B"), line(14, 26, 28, 12, "b"),
  rect(9, 10, 3, 4, "h"), hline(9, 10, 3, "H"),
  rect(24, 18, 3, 4, "h"), hline(24, 18, 3, "H"),
  hline(0, 31, 32, "k")
);

sprite("wall_sky_steel_mid2", { base: "wall_sky_steel_mid" },
  rect(14, 2, 3, 4, "h"), hline(14, 2, 3, "H"),
  rect(19, 26, 3, 4, "h"), hline(19, 26, 3, "H"),
  rect(9, 10, 3, 4, "T"), rect(24, 18, 3, 4, "b")
);

sprite("wall_sky_steel_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "D"),
  rect(0, 0, 4, 32, "d"), vline(0, 0, 32, "k"), vline(31, 0, 32, "k"),
  rect(4, 2, 26, 8, "b"), box(4, 2, 26, 8, "d"),
  vline(10, 2, 8, "d"), vline(17, 2, 8, "d"), vline(24, 2, 8, "d"),
  rect(2, 11, 28, 3, "L"), hline(2, 11, 28, "W"), box(2, 11, 28, 3, "k"),
  rect(6, 15, 20, 16, "h"), rect(7, 16, 18, 8, "H"),
  vline(16, 15, 16, "k"), box(6, 15, 20, 16, "k"),
  hline(0, 31, 32, "k")
);

// 2. Dark Charcoal & Amber-Lit Skyscraper
sprite("wall_sky_amber_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "a"),
  rect(0, 0, 4, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let y = 0; y < 32; y += 8) {
      c.hline(1, y, 30, "D");
      c.hline(4, y + 1, 27, "l");
      for (let x = 4; x < 30; x += 4) {
        c.rect(x, y + 2, 3, 5, "t");
        c.vline(x + 3, y + 1, 7, "A");
      }
    }
  },
  // Warm amber & cyan office lights
  rect(8, 2, 3, 4, "h"), hline(8, 2, 3, "H"),
  rect(20, 2, 3, 4, "h"), hline(20, 2, 3, "H"),
  rect(12, 10, 3, 4, "b"), px(13, 11, "B"),
  rect(24, 10, 3, 4, "h"), hline(24, 10, 3, "H"),
  rect(4, 18, 3, 4, "h"), hline(4, 18, 3, "H"),
  rect(16, 18, 3, 4, "h"), hline(16, 18, 3, "H"),
  rect(12, 26, 3, 4, "h"), hline(12, 26, 3, "H"),
  rect(20, 26, 3, 4, "b"), px(21, 27, "B"),
  hline(0, 31, 32, "k")
);

sprite("wall_sky_amber_mid2", { base: "wall_sky_amber_mid" },
  rect(8, 2, 3, 4, "t"), rect(24, 10, 3, 4, "t"),
  rect(12, 2, 3, 4, "h"), hline(12, 2, 3, "H"),
  rect(28, 18, 2, 4, "h"), hline(28, 18, 2, "H"),
  rect(8, 26, 3, 4, "h"), hline(8, 26, 3, "H")
);

sprite("wall_sky_amber_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "a"),
  rect(0, 0, 4, 32, "k"), vline(31, 0, 32, "k"),
  hline(1, 0, 30, "D"),
  // Illuminated lobby arcade
  (c) => {
    for (let x = 5; x < 29; x += 6) {
      c.rect(x, 6, 4, 8, "h"); c.hline(x, 6, 4, "H");
      c.rect(x, 16, 4, 15, "h"); c.rect(x + 1, 17, 2, 6, "H");
      c.box(x, 16, 4, 15, "k");
    }
  },
  hline(0, 31, 32, "k")
);

// 3. Deep Navy-Teal & Cyan Glass Skyscraper
sprite("wall_sky_teal_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "t"),
  rect(0, 0, 4, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let y = 0; y < 32; y += 8) {
      c.hline(1, y, 30, "d");
      c.hline(4, y + 1, 27, "T");
      for (let x = 5; x < 30; x += 4) {
        c.rect(x, y + 2, 3, 5, "b");
        c.px(x, y + 2, "B");
        c.vline(x + 3, y + 1, 7, "d");
      }
    }
  },
  line(7, 15, 20, 2, "B"), line(15, 29, 29, 15, "B"),
  hline(0, 31, 32, "k")
);

sprite("wall_sky_teal_mid2", { base: "wall_sky_teal_mid" },
  rect(9, 10, 3, 4, "H"), rect(21, 18, 3, 4, "H"),
  line(10, 23, 25, 8, "B")
);

sprite("wall_sky_teal_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "t"),
  rect(0, 0, 4, 32, "k"), vline(31, 0, 32, "k"),
  rect(5, 3, 24, 7, "b"), hline(5, 3, 24, "B"), box(5, 3, 24, 7, "d"),
  rect(3, 12, 26, 3, "b"), hline(3, 12, 26, "W"), box(3, 12, 26, 3, "k"),
  rect(8, 16, 16, 15, "h"), rect(9, 17, 14, 7, "H"),
  vline(16, 16, 15, "k"), box(8, 16, 16, 15, "k"),
  hline(0, 31, 32, "k")
);

// 4. Warm Terracotta & Sky-Blue Glass Skyscraper
sprite("wall_sky_terra_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "N"),
  rect(0, 0, 4, 32, "n"), vline(0, 0, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let y = 0; y < 32; y += 8) {
      c.hline(1, y, 30, "m");
      c.hline(4, y + 7, 27, "n");
      for (let x = 5; x < 30; x += 5) {
        c.rect(x, y + 2, 3, 4, "T");
        c.px(x + 1, y + 2, "b");
        c.px(x + 2, y + 3, "B");
        c.hline(x, y + 6, 3, "p");
      }
    }
  },
  rect(15, 18, 3, 4, "h"), px(16, 19, "H"),
  hline(0, 31, 32, "k")
);

sprite("wall_sky_terra_mid2", { base: "wall_sky_terra_mid" },
  rect(10, 2, 3, 4, "h"), px(11, 3, "H"),
  rect(20, 26, 3, 4, "h"), px(21, 27, "H"),
  rect(15, 18, 3, 4, "b")
);

sprite("wall_sky_terra_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "N"),
  rect(0, 0, 4, 32, "n"), vline(0, 0, 32, "k"), vline(31, 0, 32, "k"),
  rect(4, 2, 26, 3, "m"), hline(4, 2, 26, "M"),
  rect(5, 8, 22, 4, "n"), hline(5, 8, 22, "y"), box(5, 8, 22, 4, "k"),
  rect(8, 13, 16, 18, "h"), rect(9, 14, 14, 8, "H"),
  vline(16, 13, 18, "k"), box(8, 13, 16, 18, "k"),
  hline(0, 31, 32, "k")
);

// 5. Light Concrete & Ice-Glass Modernist Skyscraper
sprite("wall_sky_silver_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "p"),
  rect(0, 0, 4, 32, "C"), vline(0, 0, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let y = 0; y < 32; y += 8) {
      c.hline(1, y, 30, "P");
      c.hline(4, y + 7, 27, "c");
      for (let x = 5; x < 30; x += 5) {
        c.rect(x, y + 2, 3, 4, "T");
        c.vline(x + 1, y + 2, 3, "b");
        c.px(x + 2, y + 2, "B");
      }
    }
  },
  hline(0, 31, 32, "k")
);

sprite("wall_sky_silver_mid2", { base: "wall_sky_silver_mid" },
  rect(10, 10, 3, 4, "B"), rect(25, 2, 3, 4, "B"),
  rect(20, 18, 3, 4, "h")
);

sprite("wall_sky_silver_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "p"),
  rect(0, 0, 4, 32, "C"), vline(0, 0, 32, "k"), vline(31, 0, 32, "k"),
  rect(5, 2, 24, 6, "b"), box(5, 2, 24, 6, "c"),
  rect(4, 10, 26, 3, "P"), hline(4, 10, 26, "W"), box(4, 10, 26, 3, "k"),
  rect(8, 14, 16, 17, "h"), rect(9, 15, 14, 8, "H"),
  vline(16, 14, 17, "k"), box(8, 14, 16, 17, "k"),
  hline(0, 31, 32, "k")
);

// 5b. Dark Espresso Brick Tower (warm dark brown/charcoal with checker parapet)
sprite("wall_sky_espresso_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "n"),
  rect(0, 0, 4, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let y = 0; y < 32; y += 8) {
      c.hline(1, y, 30, "N");
      c.hline(4, y + 7, 27, "k");
      for (let x = 5; x < 30; x += 4) {
        c.rect(x, y + 2, 2, 4, "c");
        c.px(x, y + 2, "p");
      }
    }
  },
  rect(9, 10, 2, 4, "h"), rect(21, 18, 2, 4, "h"),
  hline(0, 31, 32, "k")
);

sprite("wall_sky_espresso_mid2", { base: "wall_sky_espresso_mid" },
  rect(13, 2, 2, 4, "h"), rect(25, 26, 2, 4, "h"),
  rect(9, 10, 2, 4, "c")
);

sprite("wall_sky_espresso_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "n"),
  rect(0, 0, 4, 32, "k"), vline(31, 0, 32, "k"),
  rect(5, 3, 24, 6, "N"), box(5, 3, 24, 6, "k"),
  rect(9, 12, 14, 19, "h"), rect(10, 13, 12, 8, "H"),
  vline(16, 12, 19, "k"), box(9, 12, 14, 19, "k"),
  hline(0, 31, 32, "k")
);

// 5c. Slim Gold-Lit Night Tower (deep navy-slate with bright gold window grid)
sprite("wall_sky_gold_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "d"),
  rect(0, 0, 4, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let y = 0; y < 32; y += 6) {
      c.hline(1, y, 30, "a");
      for (let x = 5; x < 30; x += 4) {
        const lit = ((x * 7 + y * 13) % 5) !== 0;
        c.rect(x, y + 1, 2, 4, lit ? "h" : "t");
        if (lit) c.px(x, y + 1, "H");
      }
    }
  },
  hline(0, 31, 32, "k")
);

sprite("wall_sky_gold_mid2", { base: "wall_sky_gold_mid" },
  rect(5, 7, 2, 4, "t"), rect(17, 13, 2, 4, "t"),
  rect(13, 1, 2, 4, "H"), rect(25, 19, 2, 4, "H")
);

sprite("wall_sky_gold_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "d"),
  rect(0, 0, 4, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let x = 5; x < 29; x += 6) {
      c.rect(x, 4, 4, 10, "h"); c.hline(x, 4, 4, "H");
      c.rect(x, 16, 4, 15, "y"); c.hline(x, 16, 4, "Y");
      c.box(x, 16, 4, 15, "k");
    }
  },
  hline(0, 31, 32, "k")
);

// 5d. Ribbed Steel-Gray Tower (vertical concrete/steel ribs + blue-gray glass)
sprite("wall_sky_slate_mid", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A"),
  rect(0, 0, 4, 32, "a"), vline(0, 0, 32, "k"), vline(31, 0, 32, "k"),
  (c) => {
    for (let x = 4; x < 31; x += 6) {
      c.vline(x, 0, 32, "L");
      c.vline(x + 1, 0, 32, "D");
      for (let y = 2; y < 30; y += 7) {
        c.rect(x + 2, y, 4, 5, "T");
        c.hline(x + 2, y, 4, "b");
      }
    }
  },
  hline(0, 31, 32, "k")
);

sprite("wall_sky_slate_mid2", { base: "wall_sky_slate_mid" },
  rect(6, 9, 4, 5, "h"), rect(18, 16, 4, 5, "B"),
  rect(24, 2, 4, 5, "h")
);

sprite("wall_sky_slate_lobby", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A"),
  rect(0, 0, 4, 32, "a"), vline(0, 0, 32, "k"), vline(31, 0, 32, "k"),
  rect(5, 2, 24, 7, "b"), box(5, 2, 24, 7, "d"),
  rect(4, 11, 26, 3, "l"), hline(4, 11, 26, "L"), box(4, 11, 26, 3, "k"),
  rect(8, 15, 16, 16, "h"), rect(9, 16, 14, 7, "H"),
  vline(16, 15, 16, "k"), box(8, 15, 16, 16, "k"),
  hline(0, 31, 32, "k")
);

// 6. Textured Skyscraper Rooftops (Antennas, Crowns, Arches, Parapets)
sprite("roof_sky_spire", { w: 32, h: 32 },
  // Transparent sky above parapet, mechanical penthouse & twin red-tipped spires
  rect(0, 20, 32, 12, "D"), box(0, 20, 32, 12, "k"),
  hline(1, 21, 30, "L"), rect(0, 20, 4, 12, "d"),
  rect(6, 14, 18, 6, "a"), box(6, 14, 18, 6, "k"), hline(7, 15, 16, "l"),
  rect(10, 10, 8, 4, "D"), box(10, 10, 8, 4, "k"),
  // Tall twin antennas with red beacons
  vline(12, 2, 8, "L"), vline(13, 4, 6, "d"), px(12, 1, "o"), px(12, 2, "R"),
  vline(21, 5, 9, "L"), px(21, 4, "o"), px(21, 5, "R")
);

sprite("roof_sky_crown", { w: 32, h: 32 },
  // Stepped Art-Deco crown
  rect(0, 22, 32, 10, "a"), box(0, 22, 32, 10, "k"), hline(1, 23, 30, "l"),
  rect(4, 16, 24, 6, "A"), box(4, 16, 24, 6, "k"), hline(5, 17, 22, "l"),
  rect(8, 10, 16, 6, "D"), box(8, 10, 16, 6, "k"), hline(9, 11, 14, "L"),
  // Glowing crown windows
  rect(11, 12, 3, 3, "h"), hline(11, 12, 3, "H"),
  rect(18, 12, 3, 3, "h"), hline(18, 12, 3, "H"),
  rect(7, 18, 4, 3, "b"), rect(21, 18, 4, 3, "b"),
  // Central spire
  vline(15, 2, 8, "L"), vline(16, 3, 7, "d"), px(15, 1, "o"), px(15, 2, "R")
);

sprite("roof_sky_arch", { w: 32, h: 32 },
  // Arched/domed teal-steel crown
  rect(0, 20, 32, 12, "t"), box(0, 20, 32, 12, "k"), hline(1, 21, 30, "b"),
  rect(4, 14, 24, 6, "T"), box(4, 14, 24, 6, "k"),
  rect(8, 10, 16, 4, "T"), box(8, 10, 16, 4, "k"), hline(9, 11, 14, "B"),
  // Glowing cyan skylight
  rect(13, 12, 6, 6, "b"), rect(14, 13, 4, 4, "B"), box(13, 12, 6, 6, "k"),
  // Twin spires
  vline(10, 4, 6, "L"), px(10, 3, "o"),
  vline(21, 3, 7, "L"), px(21, 2, "o")
);

sprite("roof_sky_parapet", { w: 32, h: 32 },
  // Textured parapet roof with vents & corner posts
  rect(0, 0, 32, 32, "C"), box(0, 0, 32, 32, "k"),
  hline(1, 1, 30, "P"), vline(1, 1, 30, "P"),
  rect(3, 3, 26, 26, "c"), box(3, 3, 26, 26, "a"),
  // Corner parapet caps
  rect(0, 0, 4, 4, "p"), box(0, 0, 4, 4, "k"),
  rect(28, 0, 4, 4, "p"), box(28, 0, 4, 4, "k"),
  rect(0, 28, 4, 4, "p"), box(0, 28, 4, 4, "k"),
  rect(28, 28, 4, 4, "p"), box(28, 28, 4, 4, "k"),
  // Twin rooftop mechanical vents
  rect(7, 8, 8, 8, "l"), box(7, 8, 8, 8, "k"), hline(8, 9, 6, "L"), circ(11, 12, 2, "d"),
  rect(18, 16, 7, 7, "l"), box(18, 16, 7, 7, "k"), hline(19, 17, 5, "L")
);

// Uniform 32x32 grid sheet (pad: 0 -> exact 32x32 cells)
sheet("urban_tileset_32x32", [
  "road_*",
  "parking_*",
  "sidewalk_*",
  "grass_*",
  "park_*",
  "rail_*",
  "wall_*",
  "roof_*",
  "prop_*",
  "tree_*",
  "bush_*",
  "overpass_*"
], { cols: 8, pad: 0 });
