// Cebu Building Tileset for Ambulansya ni Bai
// 32x32 modular tiles (roofs, facades, awnings, rooftop props) + preview scene

pal({
  k: "#12101d", // crisp outline
  d: "#1d2033", // deep shadow slate
  m: "#353b57", // mid slate
  g: "#5c6487", // steel gray
  s: "#9ba6bf", // concrete shadow
  w: "#dce3f0", // clean concrete / plaster
  W: "#ffffff", // highlight white
  R: "#8f1d2c", // deep crimson
  r: "#e03546", // emergency red
  h: "#ff7369", // coral red highlight
  T: "#7a3022", // terracotta shadow
  t: "#b84f37", // terracotta tile
  o: "#e07b42", // warm terracotta highlight
  C: "#8a6846", // coral-stone shadow
  c: "#c7a275", // coral-stone mid
  Y: "#edd3a1", // warm cream / sandstone
  B: "#183e73", // deep glass blue
  b: "#2c73b8", // mid glass blue
  q: "#7cd8ff", // cyan glass reflection
  y: "#ffd04d", // warm lit window / gold
  e: "#29694c", // dark awning green
  E: "#48a872", // bright awning green
  L: "#8ccf63", // sky-garden lawn green
  a: "#332c29", // dark mall charcoal-brown
  A: "#524843"  // mid mall charcoal-brown
})

ramps("kdmgs", "swW", "kRrh", "kTto", "kCcY", "kBbq", "keE")

// ---------------------------------------------------------------------------
// 1. Large Shopping Mall Complex (192x128 = 6x4 tiles)
// ---------------------------------------------------------------------------

sprite("_mini_car", { w: 7, h: 4, outline: "k" },
  rect(0, 0, 7, 4, "r"),
  hline(0, 0, 7, "h"),
  rect(2, 1, 3, 2, "q"),
  px(2, 1, "W")
)

sprite("_garden_tree", { outline: "k" }, `
  ..LLL..
  .LLELL.
  LEEELLL
  EEEEeLL
  .eeeee.
  ..eee..`)

sprite("mall_complex", { w: 192, h: 128 },
  // 1. Front Surface Parking Lot (y = 88..124) with clean asphalt & lane markings
  rect(14, 88, 146, 36, "d"),
  box(14, 88, 146, 36, "k"),
  // Sidewalk apron with stone slab joints + curb shadow
  rect(14, 86, 146, 5, "w"),
  hline(14, 86, 146, "W"),
  hline(14, 90, 146, "s"),
  hline(14, 91, 146, "k"),
  (c) => {
    for (let x = 20; x < 158; x += 8) {
      c.vline(x, 86, 5, "s")
    }
    // Center drive-aisle dashed line
    for (let x = 18; x < 154; x += 8) {
      c.hline(x, 106, 4, "y")
    }
    // Parking stall lines & wheel stops
    for (let x = 22; x <= 146; x += 10) {
      c.vline(x, 94, 8, "w")
      c.hline(x + 2, 93, 6, "s")
      c.vline(x, 112, 9, "w")
      c.hline(x + 2, 121, 6, "s")
    }
    // Zebra crosswalk
    for (let y = 93; y <= 119; y += 4) {
      c.rect(86, y, 7, 2, "w")
    }
  },
  // Accessible blue bays with white icon
  rect(23, 94, 8, 7, "B"), rect(24, 95, 6, 5, "b"), px(26, 97, "W"),
  rect(33, 94, 8, 7, "B"), rect(34, 95, 6, 5, "b"), px(36, 97, "W"),
  // Parked cars
  stamp("_mini_car", 44, 94, { swap: { r: "y", h: "Y" } }),
  stamp("_mini_car", 64, 94, { swap: { r: "b", h: "q" } }),
  stamp("_mini_car", 104, 94),
  stamp("_mini_car", 124, 94, { swap: { r: "w", h: "W" } }),
  stamp("_mini_car", 24, 114, { swap: { r: "E", h: "L" } }),
  stamp("_mini_car", 54, 114, { swap: { r: "r", h: "h" } }),
  stamp("_mini_car", 114, 114, { swap: { r: "y", h: "Y" } }),
  stamp("_mini_car", 134, 114, { swap: { r: "b", h: "q" } }),

  // 2. Main Back Roof + Concrete Slabs + Solar Array + HVAC (x = 4..120, y = 4..34)
  rect(4, 4, 116, 30, "s"),
  box(4, 4, 116, 30, "k"),
  rect(6, 6, 112, 26, "w"),
  hline(6, 6, 112, "W"),
  vline(6, 6, 26, "W"),
  (c) => {
    for (let x = 14; x < 114; x += 12) c.vline(x, 6, 26, "s")
    c.hline(6, 19, 112, "s")
  },
  // Solar panels with glass reflection & shadow
  (c) => {
    for (let i = 0; i < 5; i++) {
      const sx = 64 + i * 10
      c.rect(sx + 1, 9, 8, 12, "d")
      c.rect(sx, 8, 8, 12, "B")
      c.box(sx, 8, 8, 12, "k")
      c.hline(sx + 1, 12, 6, "b")
      c.hline(sx + 1, 16, 6, "b")
      c.line(sx + 1, 10, sx + 4, 9, "q")
    }
  },
  // Detailed HVAC units with fan grilles & shadows
  rect(15, 11, 12, 8, "d"), rect(14, 10, 12, 8, "g"), box(14, 10, 12, 8, "k"),
  rect(16, 12, 4, 4, "d"), rect(21, 12, 4, 4, "d"),
  rect(30, 11, 12, 8, "d"), rect(29, 10, 12, 8, "g"), box(29, 10, 12, 8, "k"),
  rect(31, 12, 4, 4, "d"), rect(36, 12, 4, 4, "d"),

  // 3. Center Rooftop Sky Garden / Green Plaza (x = 38..94, y = 26..64)
  rect(38, 26, 56, 38, "s"),
  box(38, 26, 56, 38, "k"),
  rect(41, 29, 50, 32, "w"),
  // Paver tile grid on terrace
  (c) => {
    for (let x = 45; x < 90; x += 6) c.vline(x, 29, 32, "s")
    for (let y = 33; y < 60; y += 6) c.hline(41, y, 50, "s")
  },
  // Cast shadow from back roof onto terrace
  rect(41, 29, 50, 3, "g"),
  // Green lawn island with clean pixel-art bushes & flower planters
  rect(48, 36, 36, 18, "L"),
  box(48, 36, 36, 18, "e"),
  rect(50, 38, 32, 14, "E"),
  rect(50, 38, 30, 12, "L"),
  stamp("_garden_tree", 50, 40),
  stamp("_garden_tree", 62, 40),
  stamp("_garden_tree", 74, 40),
  px(56, 39, "y"), px(58, 49, "r"), px(70, 39, "r"), px(72, 49, "y"),
  // Benches
  rect(45, 32, 7, 2, "T"), hline(45, 32, 7, "o"),
  rect(78, 32, 7, 2, "T"), hline(78, 32, 7, "o"),

  // 4. Front Mall Concourse & Glass Facade (x = 38..122, y = 64..88)
  rect(38, 64, 84, 24, "w"),
  box(38, 64, 84, 24, "k"),
  hline(39, 65, 82, "W"),
  // Architectural horizontal fascia ribs
  rect(39, 70, 82, 2, "s"),
  rect(39, 74, 82, 2, "g"),
  // Storefront glass bays with mullions & diagonal reflections
  rect(42, 77, 36, 10, "B"),
  rect(43, 78, 34, 8, "b"),
  (c) => {
    for (let x = 48; x < 76; x += 6) {
      c.vline(x, 77, 10, "d")
      c.line(x - 3, 84, x - 1, 79, "q")
    }
  },
  // Main central entrance canopy & sliding glass doors
  rect(80, 74, 20, 3, "r"), hline(80, 74, 20, "h"),
  rect(82, 77, 16, 10, "q"),
  box(82, 77, 16, 10, "k"),
  vline(90, 77, 10, "k"),
  rect(102, 77, 16, 10, "B"), rect(103, 78, 14, 8, "b"),
  line(105, 84, 109, 79, "q"),

  // 5. Left Charcoal-Brown Tower Wing (x = 4..38, y = 22..88) with cladding seams
  rect(4, 22, 34, 66, "A"),
  box(4, 22, 34, 66, "k"),
  rect(6, 24, 30, 14, "s"),
  box(6, 24, 30, 14, "k"),
  rect(8, 26, 26, 10, "g"),
  rect(4, 40, 34, 48, "A"),
  box(4, 40, 34, 48, "k"),
  hline(5, 41, 32, "C"),
  (c) => {
    for (let y = 50; y < 84; y += 8) c.hline(5, y, 32, "a")
  },
  text(21, 44, "MALL", "W", { align: "c", shadow: "a" }),
  // Store logo panels with crisp borders
  rect(8, 54, 7, 6, "o"), box(8, 54, 7, 6, "a"),
  rect(17, 54, 7, 6, "b"), box(17, 54, 7, 6, "a"),
  rect(26, 54, 7, 6, "E"), box(26, 54, 7, 6, "a"),
  rect(8, 63, 7, 6, "r"), box(8, 63, 7, 6, "a"),
  rect(17, 63, 7, 6, "y"), box(17, 63, 7, 6, "a"),
  rect(26, 63, 7, 6, "w"), box(26, 63, 7, 6, "a"),
  rect(12, 77, 18, 10, "B"), rect(13, 78, 16, 8, "b"), box(12, 77, 18, 10, "k"),
  line(15, 84, 19, 79, "q"),

  // 6. Center-Right Charcoal-Brown Feature Wing (x = 94..122, y = 18..88)
  rect(94, 18, 28, 70, "A"),
  box(94, 18, 28, 70, "k"),
  rect(96, 20, 24, 18, "s"),
  box(96, 20, 24, 18, "k"),
  rect(98, 22, 20, 14, "g"),
  hline(95, 40, 26, "C"),
  (c) => {
    for (let y = 49; y < 84; y += 8) c.hline(95, y, 26, "a")
  },
  text(108, 42, "MALL", "W", { align: "c", shadow: "a" }),
  rect(97, 52, 6, 6, "y"), rect(105, 52, 6, 6, "r"), rect(113, 52, 6, 6, "q"),
  rect(97, 61, 6, 6, "E"), rect(105, 61, 6, 6, "w"), rect(113, 61, 6, 6, "o"),
  rect(100, 76, 16, 11, "q"), box(100, 76, 16, 11, "k"), vline(108, 76, 11, "k"),

  // 7. Right Multi-Story Parking Garage + Rooftop Lot (x = 122..188, y = 8..88)
  rect(122, 8, 66, 48, "g"),
  box(122, 8, 66, 48, "k"),
  rect(124, 10, 62, 44, "s"),
  // Parapet wall highlight & shadow
  hline(124, 10, 62, "w"),
  hline(124, 53, 62, "m"),
  (c) => {
    for (let x = 128; x <= 178; x += 10) {
      c.vline(x, 12, 7, "w")
      c.vline(x, 32, 7, "w")
      c.vline(x, 44, 7, "w")
    }
    // Drive lane dashes
    for (let x = 128; x <= 178; x += 8) {
      c.hline(x, 25, 4, "y")
    }
  },
  stamp("_mini_car", 129, 13, { swap: { r: "b", h: "q" } }),
  stamp("_mini_car", 149, 13),
  stamp("_mini_car", 169, 13, { swap: { r: "y", h: "Y" } }),
  stamp("_mini_car", 139, 33, { swap: { r: "w", h: "W" } }),
  stamp("_mini_car", 159, 33, { swap: { r: "E", h: "L" } }),
  stamp("_mini_car", 129, 45, { swap: { r: "y", h: "Y" } }),
  stamp("_mini_car", 169, 45, { swap: { r: "b", h: "q" } }),
  // 3-story parking garage facade with vertical structural columns
  rect(122, 56, 66, 32, "w"),
  box(122, 56, 66, 32, "k"),
  hline(123, 57, 64, "W"),
  rect(124, 60, 62, 4, "d"),
  rect(124, 68, 62, 4, "d"),
  rect(124, 76, 62, 4, "d"),
  rect(124, 83, 62, 4, "m"),
  (c) => {
    for (let x = 135; x < 182; x += 14) {
      c.vline(x, 58, 29, "s")
      c.vline(x + 1, 58, 29, "w")
    }
  }
)

// ---------------------------------------------------------------------------
// 2. Sari-Sari / Public Market Shophouse Tiles (32x32)
// ---------------------------------------------------------------------------

sprite("market_roof", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "s"),
  box(0, 0, 32, 32, "k"),
  // Corrugated tin ribs
  (c) => {
    for (let x = 2; x < 30; x += 3) {
      c.vline(x, 2, 28, "w")
      c.vline(x + 1, 2, 28, "g")
    }
  },
  // Ridge cap & rust streak
  rect(1, 14, 30, 3, "m"),
  hline(1, 14, 30, "w"),
  rect(6, 5, 4, 3, "T"),
  rect(7, 8, 2, 4, "t")
)

sprite("market_facade", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "Y"),
  box(0, 0, 32, 32, "k"),
  // Upper wooden shutters & sign
  rect(1, 1, 30, 3, "C"),
  rect(4, 6, 7, 7, "T"),
  box(4, 6, 7, 7, "k"),
  rect(21, 6, 7, 7, "T"),
  box(21, 6, 7, 7, "k"),
  rect(13, 7, 6, 5, "y"),
  // Striped market awning (red/white)
  rect(1, 15, 30, 6, "r"),
  (c) => {
    for (let x = 3; x < 30; x += 4) {
      c.rect(x, 15, 2, 6, "w")
    }
  },
  hline(1, 15, 30, "h"),
  hline(1, 21, 30, "k"),
  // Roll-up steel shutter & open stall counter
  rect(4, 22, 11, 9, "g"),
  hline(4, 24, 11, "s"),
  hline(4, 26, 11, "s"),
  hline(4, 28, 11, "m"),
  rect(17, 22, 11, 9, "d"),
  rect(18, 26, 9, 4, "c")
)

// ---------------------------------------------------------------------------
// 3. Heritage Coral-Stone Building Tiles (32x32)
// ---------------------------------------------------------------------------

sprite("heritage_roof", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "t"),
  box(0, 0, 32, 32, "k"),
  // Terracotta clay tile courses
  (c) => {
    for (let y = 3; y < 30; y += 4) {
      c.hline(1, y, 30, "T")
      c.hline(1, y + 1, 30, "o")
    }
  },
  // Ridge beam
  rect(1, 13, 30, 4, "T"),
  hline(1, 14, 30, "o")
)

sprite("heritage_facade", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "c"),
  box(0, 0, 32, 32, "k"),
  // Subtle stone courses
  hline(1, 8, 30, "C"),
  hline(1, 16, 30, "C"),
  hline(1, 24, 30, "C"),
  // Capiz-shell arched windows with dark shutters
  rect(5, 5, 8, 9, "Y"),
  box(5, 5, 8, 9, "T"),
  vline(9, 5, 9, "T"),
  hline(5, 9, 8, "T"),
  rect(19, 5, 8, 9, "Y"),
  box(19, 5, 8, 9, "T"),
  vline(23, 5, 9, "T"),
  hline(19, 9, 8, "T"),
  // Arched timber double door
  rect(11, 19, 10, 12, "T"),
  box(11, 19, 10, 12, "k"),
  vline(16, 19, 12, "k"),
  px(14, 25, "y"), px(18, 25, "y"),
  // Base grime
  hline(1, 30, 30, "C")
)

// ---------------------------------------------------------------------------
// 4. Modern Cebu IT Park Mid-Rise Tiles (32x32)
// ---------------------------------------------------------------------------

sprite("modern_roof", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "m"),
  box(0, 0, 32, 32, "k"),
  rect(2, 2, 28, 28, "d"),
  box(2, 2, 28, 28, "g"),
  // Rooftop HVAC & solar array
  rect(5, 5, 9, 7, "s"),
  box(5, 5, 9, 7, "k"),
  rect(7, 7, 5, 3, "m"),
  rect(17, 6, 10, 8, "B"),
  box(17, 6, 10, 8, "q"),
  vline(22, 6, 8, "B"),
  // Roof access hatch
  rect(6, 19, 8, 7, "g"),
  box(6, 19, 8, 7, "k")
)

sprite("modern_facade", { w: 32, h: 32 },
  rect(0, 0, 32, 32, "d"),
  box(0, 0, 32, 32, "k"),
  // Curtain wall glass bands with warm lit offices
  rect(2, 3, 28, 9, "B"),
  rect(3, 4, 8, 7, "b"),
  rect(12, 4, 8, 7, "y"),
  rect(21, 4, 8, 7, "b"),
  line(4, 9, 8, 5, "q"),
  rect(2, 14, 28, 9, "B"),
  rect(3, 15, 8, 7, "b"),
  rect(12, 15, 8, 7, "b"),
  rect(21, 15, 8, 7, "y"),
  line(13, 20, 17, 16, "q"),
  // Lobby entrance
  rect(10, 25, 12, 6, "q"),
  box(10, 25, 12, 6, "g"),
  vline(16, 25, 6, "k")
)

// ---------------------------------------------------------------------------
// 5. Assembled Preview Scene (to inspect all 4 buildings side-by-side)
// ---------------------------------------------------------------------------

scene("buildings_preview", { w: 344, h: 148, bg: "d" },
  // Sidewalk ground
  rect(0, 122, 344, 26, "g"),
  hline(0, 122, 344, "w"),
  hline(0, 138, 344, "k"),
  rect(0, 139, 344, 9, "m"),

  // Massive Shopping Mall Complex (192x128)
  stamp("mall_complex", 8, 10),

  // Market Shophouse
  stamp("market_roof", 216, 62),
  stamp("market_facade", 216, 94),

  // Heritage Coral-Stone
  stamp("heritage_roof", 256, 62),
  stamp("heritage_facade", 256, 94),

  // Modern IT Park
  stamp("modern_roof", 296, 62),
  stamp("modern_facade", 296, 94)
)

sheet("cebu_buildings", ["mall_complex", "market_*", "heritage_*", "modern_*"], { pad: 2 })
