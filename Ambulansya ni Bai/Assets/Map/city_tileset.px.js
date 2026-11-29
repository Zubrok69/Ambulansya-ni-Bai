// Ambulansya ni Bai — Detailed Urban Pixel Art Tileset
// Richly textured after the 3 reference sheets & city_map_40x30_compact.json

pal({
  k: "#181a22", // deep ink / outline
  // Asphalt ramp (dark -> light)
  a: "#282c36",
  A: "#353a47",
  s: "#444a59",
  S: "#586073",
  // Concrete / Sidewalk ramp (dark -> light)
  c: "#69645e",
  C: "#8a837b",
  p: "#aba399",
  P: "#ccc4b8",
  // Road markings (white / warm yellow)
  w: "#ded9ce",
  W: "#f7f5f0",
  y: "#cf9b3e",
  Y: "#f2cd6d",
  // Grass / Foliage ramp (dark -> light)
  f: "#233b27",
  F: "#365936",
  g: "#527d46",
  G: "#79a658",
  q: "#9ec472", // bright leaf highlight
  // Glass tower ramp
  t: "#1e3845",
  T: "#2d5263",
  b: "#43778f",
  B: "#6ea8c2",
  // Terracotta / Red roof & brick
  r: "#662a26",
  R: "#964138",
  o: "#bf614e",
  O: "#db866b",
  // Blue roof / vending
  u: "#293954",
  U: "#3e5780",
  v: "#5c7ead",
  V: "#83a6d4",
  // Warm tan / ochre building
  n: "#664d34",
  N: "#8a6b4b",
  m: "#ad8b65",
  M: "#cfb08a",
  // Dark office / metal
  d: "#20242e",
  D: "#2f3542",
  l: "#4a5263",
  L: "#7b8496",
  // Warm window glow
  h: "#d99338",
  H: "#f7d47c",
});

ramps(
  "kaAsS",
  "kcCpP",
  "kfFgGq",
  "ktTbB",
  "krRoO",
  "kuUvV",
  "knNmM",
  "kdDlL",
  "khH",
  "kyY"
);

// ============================================================================
// 1. GROUND & ROAD TILES (32x32)
// ============================================================================

// Textured asphalt base with subtle tire-wear tracks & aggregate patches
sprite("_asphalt_base", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A"),
  // Subtle darker tire-wear tracks in upper & lower lanes
  rect(0, 7, 32, 5, "a"),
  rect(0, 20, 32, 5, "a"),
  // Re-break tire tracks with mid asphalt streaks so it reads as worn road
  hline(2, 9, 10, "A"), hline(18, 9, 9, "A"),
  hline(6, 22, 11, "A"), hline(22, 22, 8, "A"),
  // Small tar patches / aggregate
  rect(4, 14, 3, 2, "a"),
  rect(19, 6, 2, 2, "s"),
  rect(25, 17, 3, 2, "a"),
  hline(11, 26, 4, "s")
);

// ID 0: Sidewalk / Concrete Ground Slab (32x32, clean seamless 2x2 paving slabs)
sprite("tile_0_sidewalk", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "p"),
  // Soft top-left highlight & bottom-right seam per 16x16 slab (no loud repeating props)
  hline(0, 0, 15, "P"), vline(0, 0, 15, "P"),
  hline(16, 0, 16, "P"), vline(16, 0, 15, "P"),
  hline(0, 16, 15, "P"), vline(0, 16, 16, "P"),
  hline(16, 16, 16, "P"), vline(16, 16, 16, "P"),
  hline(0, 15, 32, "C"), vline(15, 0, 32, "C"),
  hline(0, 31, 32, "C"), vline(31, 0, 32, "C")
);

// ID 1: Horizontal 2-Lane Road (32x32, clean curbs, gutter & dashed center line)
sprite("tile_1_road_h", { w: 32, h: 32 },
  stamp("_asphalt_base", 0, 0),
  // Top curb
  hline(0, 0, 32, "P"),
  rect(0, 1, 32, 2, "p"),
  hline(0, 3, 32, "c"),
  hline(0, 4, 32, "a"),
  // Bottom curb
  hline(0, 27, 32, "a"),
  hline(0, 28, 32, "c"),
  rect(0, 29, 32, 2, "p"),
  hline(0, 31, 32, "C"),
  // Curb stone joints every 16px
  vline(15, 0, 4, "c"), vline(31, 0, 4, "c"),
  vline(7, 28, 4, "c"), vline(23, 28, 4, "c"),
  // Dashed center lane line
  rect(2, 15, 9, 2, "w"), hline(2, 15, 9, "W"),
  rect(18, 15, 9, 2, "w"), hline(18, 15, 9, "W")
);

// ID 2: Vertical 2-Lane Road (32x32)
sprite("tile_2_road_v", { base: "tile_1_road_h", rot: 90 });

// ID 3: 4-Way Intersection (32x32, beveled corner curbs + subtle wear)
sprite("tile_3_road_cross", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "A"),
  rect(6, 6, 20, 20, "a"),
  rect(9, 9, 14, 14, "A"),
  // 4 corner curb blocks with beveled rims
  rect(0, 0, 4, 4, "p"), hline(0, 0, 4, "P"), vline(0, 0, 4, "P"),
  hline(0, 4, 5, "c"), vline(4, 0, 5, "c"),
  rect(28, 0, 4, 4, "p"), hline(28, 0, 4, "P"),
  hline(27, 4, 5, "c"), vline(27, 0, 5, "c"),
  rect(0, 28, 4, 4, "p"), vline(0, 28, 4, "P"),
  hline(0, 27, 5, "c"), vline(4, 27, 5, "c"),
  rect(28, 28, 4, 4, "p"),
  hline(27, 27, 5, "c"), vline(27, 27, 5, "c")
);

// ID 4: Crosswalk / Intersection Approach (32x32)
sprite("tile_4_crosswalk_h", { w: 32, h: 32 },
  stamp("_asphalt_base", 0, 0),
  hline(0, 0, 32, "P"), rect(0, 1, 32, 2, "p"), hline(0, 3, 32, "c"), hline(0, 4, 32, "a"),
  hline(0, 27, 32, "a"), hline(0, 28, 32, "c"), rect(0, 29, 32, 2, "p"), hline(0, 31, 32, "C"),
  vline(8, 0, 4, "c"), vline(24, 0, 4, "c"),
  vline(12, 28, 4, "c"), vline(28, 28, 4, "c"),
  // Zebra stripes with top highlight & worn edge
  rect(5, 7, 18, 3, "w"), hline(5, 7, 18, "W"),
  rect(5, 12, 18, 3, "w"), hline(5, 12, 18, "W"),
  rect(5, 17, 18, 3, "w"), hline(5, 17, 18, "W"),
  rect(5, 22, 18, 3, "w"), hline(5, 22, 18, "W"),
  // Stop line
  rect(27, 6, 2, 20, "w"), vline(27, 6, 20, "W")
);

sprite("tile_4_crosswalk_v", { base: "tile_4_crosswalk_h", rot: 90 });

// Road Corner (curved curb)
sprite("tile_road_corner", { w: 32, h: 32 },
  stamp("_asphalt_base", 0, 0),
  hline(0, 0, 32, "P"), rect(0, 1, 32, 2, "p"), hline(0, 3, 32, "c"),
  vline(0, 0, 32, "P"), rect(1, 0, 2, 32, "p"), vline(3, 0, 32, "c"),
  // Inner bottom-right corner curb
  rect(26, 26, 6, 6, "p"), hline(26, 26, 6, "P"), vline(26, 26, 6, "P"),
  box(25, 25, 7, 7, "c"),
  // Dashed curve line
  hline(25, 15, 4, "W"),
  hline(20, 17, 3, "w"),
  vline(17, 20, 3, "w"),
  vline(15, 25, 4, "W")
);

// Parking Lot Tile (32x32, bays + wheel stops)
sprite("tile_parking", { w: 32, h: 32 },
  stamp("_asphalt_base", 0, 0),
  hline(2, 3, 28, "W"),
  vline(2, 3, 11, "w"), vline(11, 3, 11, "w"), vline(20, 3, 11, "w"), vline(29, 3, 11, "w"),
  // Concrete wheel stops in top bays
  rect(4, 5, 5, 2, "p"), rect(13, 5, 5, 2, "p"), rect(22, 5, 5, 2, "p"),
  hline(2, 28, 28, "W"),
  vline(2, 18, 11, "w"), vline(11, 18, 11, "w"), vline(20, 18, 11, "w"), vline(29, 18, 11, "w"),
  // Wheel stops in bottom bays
  rect(4, 25, 5, 2, "p"), rect(13, 25, 5, 2, "p"), rect(22, 25, 5, 2, "p")
);

// ID 5: City Border / Highway Barrier (32x32)
sprite("tile_5_border", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "d"),
  rect(0, 0, 32, 13, "a"),
  rect(0, 23, 32, 9, "p"),
  hline(0, 23, 32, "P"),
  // Concrete jersey barrier with top highlight & shadow
  rect(0, 13, 32, 9, "C"),
  hline(0, 13, 32, "P"),
  hline(0, 14, 32, "p"),
  hline(0, 21, 32, "c"),
  hline(0, 22, 32, "k"),
  // Joint seams & hazard reflectors
  vline(15, 13, 9, "c"),
  vline(31, 13, 9, "c"),
  rect(4, 16, 4, 3, "y"), hline(4, 16, 4, "Y"),
  rect(19, 16, 4, 3, "y"), hline(19, 16, 4, "Y")
);

// ID 6: Park / Plaza Grass Tile (32x32, lush grass clusters + brick/stone curb)
sprite("_grass_clump", "Fg\nGf");
sprite("tile_6_park", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "F"),
  // Soft mowing/sunlight bands
  rect(3, 3, 12, 26, "g"),
  rect(3, 3, 26, 6, "g"),
  scatter("_grass_clump", 3, 3, 26, 26, 16, { on: "Fg", clip: true, rflip: "x" }),
  // Stone border with top-left bevel & inner shadow
  box(0, 0, 32, 32, "c"),
  hline(1, 1, 30, "P"),
  vline(1, 1, 30, "P"),
  hline(2, 2, 28, "f"),
  vline(2, 2, 28, "f"),
  hline(1, 30, 30, "C"),
  vline(30, 1, 30, "C")
);

// ============================================================================
// 2. BUILDING MODULAR PIECES (Richly Textured Roofs & Facades)
// ============================================================================

// Pitched Shingled Roof (32x32, weathered staggered tiles, 3D ridge cap & eaves)
sprite("roof_shingle_blue", { w: 32, h: 32 },
  rect(0, 0, 15, 32, "U"),
  rect(17, 0, 15, 32, "u"),
  (c) => {
    for (let y = 0; y < 28; y += 4) {
      // Top bevel & bottom overlap shadow per tile row
      c.hline(0, y, 15, "v");
      c.hline(0, y + 3, 15, "u");
      c.hline(17, y, 15, "U");
      c.hline(17, y + 3, 15, "k");
      // Staggered vertical tile joints + subtle tonal variation per tile
      const off = (y % 8 === 0) ? 2 : 0;
      for (let x = off; x < 14; x += 4) {
        c.vline(x, y + 1, 2, "u");
        if ((x + y) % 12 === 0 && x + 2 < 14) c.rect(x + 1, y + 1, 2, 2, "v");
      }
      for (let x = 18 + off; x < 31; x += 4) {
        c.vline(x, y + 1, 2, "k");
        if ((x + y) % 12 === 2 && x + 2 < 31) c.rect(x + 1, y + 1, 2, 2, "U");
      }
    }
  },
  // 3D segmented ridge cap down center
  rect(14, 0, 4, 32, "v"),
  vline(14, 0, 32, "V"),
  vline(17, 0, 32, "u"),
  (c) => {
    for (let y = 3; y < 29; y += 4) {
      c.hline(14, y, 4, "U");
      c.px(14, y, "v");
    }
  },
  // Eaves trim & deep gutter shadow
  hline(0, 28, 32, "V"),
  hline(0, 29, 32, "k"),
  rect(0, 30, 32, 2, "d")
);

sprite("roof_shingle_red", { base: "roof_shingle_blue", swap: { u: "r", U: "R", v: "o", V: "O" } });
sprite("roof_shingle_tan", { base: "roof_shingle_blue", swap: { u: "n", U: "N", v: "m", V: "M" } });

// Flat Concrete Roof (32x32, horizontal parapet so adjacent roof tiles merge cleanly)
sprite("roof_flat", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "C"),
  // Top parapet rim & inner drop shadow
  hline(0, 0, 32, "k"),
  hline(0, 1, 32, "P"),
  rect(0, 2, 32, 2, "c"),
  // Bottom parapet rim
  hline(0, 30, 32, "p"),
  hline(0, 31, 32, "k"),
  // Subtle slab seam
  hline(0, 16, 32, "c"),
  vline(16, 4, 26, "c")
);

// Helipad Roof (64x64, concrete slabs, tire scuffs, 3D rim, crisp H)
sprite("roof_helipad", { w: 64, h: 64 },
  rect(0, 0, 64, 64, "A"),
  // Concrete expansion grid
  hline(4, 21, 56, "a"), hline(4, 43, 56, "a"),
  vline(21, 4, 56, "a"), vline(43, 4, 56, "a"),
  // Subtle landing scuff streaks
  rect(16, 28, 8, 3, "a"), rect(38, 34, 9, 3, "a"),
  // Top-left inner parapet shadow
  rect(3, 3, 58, 2, "a"),
  rect(3, 3, 2, 58, "a"),
  // Outer parapet wall
  box(0, 0, 64, 64, "k"),
  hline(1, 1, 62, "P"), vline(1, 1, 62, "P"),
  hline(2, 2, 60, "p"), vline(2, 2, 60, "p"),
  hline(1, 62, 62, "C"), vline(62, 1, 62, "C"),
  // Helipad safety ring
  ring(32, 32, 22, "y"),
  ring(32, 32, 21, "Y"),
  // Big H with shadow & top highlight
  rect(24, 21, 4, 24, "a"),
  rect(38, 21, 4, 24, "a"),
  rect(23, 20, 4, 24, "w"), hline(23, 20, 4, "W"),
  rect(37, 20, 4, 24, "w"), hline(37, 20, 4, "W"),
  rect(27, 30, 10, 4, "w"), hline(27, 30, 10, "W"),
  // Corner floodlight beacons
  rect(5, 5, 4, 4, "k"), rect(6, 6, 2, 2, "O"),
  rect(55, 5, 4, 4, "k"), rect(56, 6, 2, 2, "O"),
  rect(5, 55, 4, 4, "k"), rect(6, 56, 2, 2, "O"),
  rect(55, 55, 4, 4, "k"), rect(56, 56, 2, 2, "O")
);

// Rooftop AC & Garden (32x32, brick planter with leafy shrubs + detailed HVAC)
sprite("roof_ac_garden", { base: "roof_flat" },
  // Brick planter box with cast shadow
  rect(18, 6, 11, 22, "c"),
  rect(17, 5, 11, 22, "R"),
  box(17, 5, 11, 22, "k"),
  hline(18, 6, 9, "o"),
  rect(18, 7, 9, 19, "f"),
  circ(22, 11, 3, "F"), circ(21, 10, 2, "g"),
  circ(23, 17, 3, "F"), circ(22, 16, 2, "g"),
  circ(22, 22, 2, "g"),
  // HVAC unit with fan grille & copper pipe
  rect(6, 19, 10, 8, "c"),
  rect(5, 18, 10, 8, "L"),
  box(5, 18, 10, 8, "k"),
  hline(6, 19, 8, "P"),
  circ(9, 22, 2, "d"), px(9, 22, "l"),
  vline(13, 20, 4, "d")
);

// Facade: Glass Tower (32x32, seamless horizontally across multi-tile buildings)
sprite("wall_glass_tower", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "T"),
  // Dark structural floor spandrel bands
  rect(0, 13, 32, 3, "t"), hline(0, 13, 32, "d"),
  rect(0, 29, 32, 3, "t"), hline(0, 29, 32, "d"),
  // Subtle interior blinds / ceiling lights in select panes
  rect(2, 3, 5, 3, "t"),
  rect(18, 18, 5, 3, "h"),
  rect(10, 18, 5, 2, "t"),
  // Diagonal sky reflection bands
  line(2, 7, 7, 2, "b"), line(3, 7, 7, 3, "B"),
  line(9, 15, 22, 2, "b"), line(10, 15, 23, 2, "B"),
  line(16, 23, 30, 9, "b"), line(17, 23, 30, 10, "B"),
  line(3, 30, 14, 19, "b"),
  // Anodized mullions with specular edge
  (c) => {
    for (let x = 0; x < 32; x += 8) {
      c.vline(x, 0, 32, "d");
      if (x + 1 < 32) c.vline(x + 1, 0, 32, "l");
    }
    for (let y = 0; y < 32; y += 8) {
      c.hline(0, y, 32, "d");
      if (y + 1 < 32) c.hline(0, y + 1, 32, "b");
    }
  }
);

// Facade: Concrete Tower (32x32, seamless horizontally)
sprite("wall_concrete_tower", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "C"),
  vline(15, 1, 30, "P"), vline(16, 1, 30, "c"),
  hline(0, 0, 32, "P"),
  hline(0, 15, 32, "c"), hline(0, 16, 32, "P"),
  hline(0, 31, 32, "k"),
  // Rain-stain streaks under sills
  vline(5, 13, 2, "c"), vline(11, 13, 2, "c"),
  vline(20, 13, 2, "c"), vline(27, 29, 2, "c"),
  // Recessed windows with lintel shadow, glass sheen & stone sill
  rect(4, 4, 9, 8, "t"), hline(4, 4, 9, "d"), box(4, 4, 9, 8, "d"),
  line(5, 9, 9, 5, "b"), hline(4, 12, 9, "P"),
  rect(19, 4, 9, 8, "t"), hline(19, 4, 9, "d"), box(19, 4, 9, 8, "d"),
  line(20, 9, 24, 5, "b"), hline(19, 12, 9, "P"),
  rect(4, 20, 9, 8, "t"), hline(4, 20, 9, "d"), box(4, 20, 9, 8, "d"),
  line(5, 25, 9, 21, "b"), hline(4, 28, 9, "P"),
  rect(19, 20, 9, 8, "T"), hline(19, 20, 9, "d"), box(19, 20, 9, 8, "d"),
  line(20, 25, 24, 21, "B"), hline(19, 28, 9, "P")
);

// Facade: Dark Office (32x32, seamless horizontally)
sprite("wall_dark_office", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "D"),
  vline(11, 0, 32, "d"), vline(12, 0, 32, "l"),
  vline(20, 0, 32, "d"), vline(21, 0, 32, "l"),
  hline(0, 0, 32, "l"),
  hline(0, 15, 32, "d"), hline(0, 16, 32, "l"),
  hline(0, 31, 32, "k"),
  // Windows with metallic frames & interior blinds/lights
  rect(4, 3, 6, 9, "t"), hline(5, 5, 4, "T"), box(4, 3, 6, 9, "l"), hline(4, 12, 6, "L"),
  rect(13, 3, 6, 9, "h"), rect(14, 4, 4, 4, "H"), box(13, 3, 6, 9, "l"), hline(13, 12, 6, "L"),
  rect(22, 3, 6, 9, "t"), hline(23, 5, 4, "T"), box(22, 3, 6, 9, "l"), hline(22, 12, 6, "L"),
  rect(4, 19, 6, 9, "h"), rect(5, 20, 4, 4, "H"), box(4, 19, 6, 9, "l"), hline(4, 28, 6, "L"),
  rect(13, 19, 6, 9, "t"), hline(14, 21, 4, "T"), box(13, 19, 6, 9, "l"), hline(13, 28, 6, "L"),
  rect(22, 19, 6, 9, "t"), hline(23, 21, 4, "T"), box(22, 19, 6, 9, "l"), hline(22, 28, 6, "L")
);

// Facade: Apartment / Shop (32x32, seamless horizontally)
sprite("wall_apartment_shop", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "N"),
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
  rect(4, 4, 8, 9, "t"), line(5, 9, 9, 5, "b"), box(4, 4, 8, 9, "n"), hline(3, 13, 10, "M"),
  rect(20, 4, 8, 9, "t"), line(21, 9, 25, 5, "b"), box(20, 4, 8, 9, "n"), hline(19, 13, 10, "M"),
  rect(4, 18, 8, 9, "h"), rect(5, 19, 4, 4, "H"), box(4, 18, 8, 9, "n"), hline(3, 27, 10, "M"),
  rect(20, 18, 8, 9, "t"), line(21, 23, 25, 19, "b"), box(20, 18, 8, 9, "n"), hline(19, 27, 10, "M")
);

// Ground-floor Storefront with Lit Sign, Pleated Awning & Display Window (32x32)
sprite("wall_shop_base", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "m"),
  hline(1, 1, 30, "M"),
  // Lit shop sign board
  rect(4, 2, 24, 3, "d"), hline(6, 3, 20, "H"),
  // Pleated striped awning with scalloped bottom edge
  (c) => {
    for (let x = 1; x < 31; x += 4) {
      c.rect(x, 6, 2, 7, "R");
      c.hline(x, 6, 2, "o");
      c.rect(x + 2, 6, 2, 7, "w");
      c.hline(x + 2, 6, 2, "W");
    }
  },
  hline(1, 13, 30, "r"),
  hline(1, 14, 30, "n"), // awning cast shadow
  // Framed glass door with handle & lit display window
  rect(4, 16, 10, 15, "T"), line(5, 25, 11, 19, "B"), vline(12, 22, 3, "P"), box(4, 16, 10, 15, "k"),
  rect(18, 16, 10, 10, "h"), rect(19, 17, 8, 4, "H"), box(18, 16, 10, 10, "k"),
  // Stone dado under display window
  rect(18, 27, 10, 4, "C"), hline(18, 27, 10, "p"),
  box(0, 0, 32, 32, "k")
);

// ============================================================================
// 3. PROPS & FOLIAGE
// ============================================================================

// Street Tree (32x32, organic notched leaf clusters, dappled foliage + shadow)
sprite("_leaf_dark",  ".f.\nffF\n.F.");
sprite("_leaf_mid",   ".F.\nFgF\n.g.");
sprite("_leaf_light", ".g.\ngGq\n.G.");

// Sculpted organic canopy (irregular leaf-cluster puffs + deep shadow crevices + selout)
sprite("_tree_canopy", { w: 28, h: 22, selout: "k" },
  // Deep shadow base puffs (irregular silhouette)
  circ(14, 13, 6, "f"),
  circ(7, 12, 4, "f"),
  circ(21, 12, 4, "f"),
  circ(9, 16, 3, "f"),
  circ(19, 16, 3, "f"),
  circ(14, 6, 4, "f"),
  circ(10, 8, 3, "f"),
  circ(18, 8, 3, "f"),
  // Carve subtle notches between outer puffs so silhouette is leafy, not smooth
  px(3, 9, "_"), px(24, 9, "_"),
  px(6, 17, "_"), px(22, 17, "_"),
  // Mid-tone leaf clumps with dark shadow crevices between them
  circ(13, 11, 4, "F"),
  circ(7, 10, 3, "F"),
  circ(20, 11, 3, "F"),
  circ(10, 7, 3, "F"),
  circ(17, 7, 3, "F"),
  circ(14, 15, 3, "F"),
  // Shadow pockets between clumps for 3D depth
  hline(12, 10, 2, "f"), hline(16, 12, 3, "f"), hline(8, 13, 3, "f"),
  // Dappled leaf cluster texture
  scatter("_leaf_dark",  4, 3, 19, 15, 18, { on: "fF", clip: true, rflip: "xy" }),
  scatter("_leaf_mid",   4, 2, 18, 13, 22, { on: "fFg", clip: true, rflip: "xy" }),
  // Top-left sunlit leaf puffs
  circ(10, 6, 3, "g"),
  circ(16, 5, 2, "g"),
  circ(6, 9, 2, "g"),
  circ(13, 9, 2, "g"),
  scatter("_leaf_light", 4, 2, 13, 9, 12, { on: "FgG", clip: true, rflip: "xy" }),
  // Crisp top-left leaf highlights
  hline(9, 4, 2, "q"),
  hline(6, 7, 2, "q"),
  hline(14, 4, 2, "q")
);

sprite("prop_tree", { w: 32, h: 32 },
  // Cast shadow on ground
  ellipse(18, 27, 9, 3, "a"),
  // Textured bark trunk + 2px root flares
  rect(14, 19, 4, 8, "N"),
  vline(17, 19, 8, "n"),
  hline(12, 26, 2, "n"), hline(18, 26, 2, "n"),
  box(14, 19, 4, 8, "k"),
  stamp("_tree_canopy", 1, 0)
);

// Street Lamp (16x32)
sprite("prop_street_lamp", { w: 16, h: 32, outline: "k" },
  rect(5, 26, 6, 4, "l"), hline(6, 26, 4, "L"),
  rect(7, 6, 2, 20, "L"), vline(8, 6, 20, "l"),
  rect(7, 4, 7, 2, "L"),
  rect(10, 6, 4, 3, "H"), hline(11, 7, 2, "W")
);

// Vending Machines (16x24)
sprite("prop_vending_blue", { w: 16, h: 24, outline: "k" },
  rect(1, 1, 14, 22, "U"),
  hline(1, 1, 14, "V"),
  vline(14, 2, 21, "u"),
  rect(3, 3, 10, 9, "W"),
  hline(4, 5, 8, "R"),
  hline(4, 7, 8, "Y"),
  hline(4, 9, 8, "B"),
  rect(3, 15, 7, 4, "d"),
  hline(4, 16, 5, "a"),
  rect(11, 13, 2, 4, "L")
);

sprite("prop_vending_red", { base: "prop_vending_blue", swap: { u: "r", U: "R", V: "O" } });

// Vehicles (imported from user-provided sprites, preserving aspect ratio & true colors)
sprite("prop_car_purple", { w: 32, h: 32, crop: true },
  image("C:/Users/Heide/.gemini/antigravity/brain/daf85967-ca98-46e3-b2e5-4085154e93c8/.user_uploaded/media_1795835531910_449672d7.png", 0, 0, { h: 32, palette: false })
);

sprite("prop_car_blue", { w: 32, h: 32, crop: true },
  image("C:/Users/Heide/.gemini/antigravity/brain/daf85967-ca98-46e3-b2e5-4085154e93c8/.user_uploaded/media_1795835531905_8b4755db.png", 0, 0, { h: 32, palette: false })
);

sprite("prop_truck", { w: 64, h: 48, crop: true },
  image("C:/Users/Heide/.gemini/antigravity/brain/daf85967-ca98-46e3-b2e5-4085154e93c8/.user_uploaded/media_1795835531887_5c4bb935.png", 0, 0, { h: 48, palette: false })
);

sprite("prop_car_stripe", { w: 32, h: 32, crop: true },
  image("C:/Users/Heide/.gemini/antigravity/brain/daf85967-ca98-46e3-b2e5-4085154e93c8/.user_uploaded/media_1795835531904_aad708bf.png", 0, 0, { h: 32, palette: false })
);

// Pedestrian Overpass (64x32)
sprite("prop_overpass", { w: 64, h: 32, outline: "k" },
  rect(14, 16, 4, 14, "c"), vline(14, 16, 14, "C"),
  rect(46, 16, 4, 14, "c"), vline(46, 16, 14, "C"),
  rect(12, 8, 40, 8, "C"),
  hline(12, 8, 40, "P"),
  hline(12, 10, 40, "l"),
  hline(12, 15, 40, "c"),
  poly([0, 28, 12, 14, 12, 22, 4, 30], "C"),
  poly([64, 28, 52, 14, 52, 22, 60, 30], "C"),
  hline(12, 6, 40, "L"),
  line(0, 24, 12, 6, "L"),
  line(64, 24, 52, 6, "L")
);

// Traffic Cones (16x16)
sprite("prop_cones", { w: 16, h: 16 },
  rect(2, 11, 5, 2, "k"), rect(3, 7, 3, 4, "o"), hline(3, 9, 3, "W"), px(4, 6, "O"),
  rect(9, 10, 5, 2, "k"), rect(10, 6, 3, 4, "o"), hline(10, 8, 3, "W"), px(11, 5, "O")
);

// Park Bench (24x12)
sprite("prop_bench", { w: 24, h: 12, outline: "k" },
  rect(2, 2, 20, 3, "N"),
  hline(2, 2, 20, "M"),
  rect(2, 6, 20, 3, "n"),
  hline(2, 6, 20, "N"),
  rect(3, 9, 2, 2, "d"),
  rect(19, 9, 2, 2, "d")
);

sheet("city_tileset", ["tile_*", "roof_*", "wall_*", "prop_*"], { cols: 6, pad: 1 });
