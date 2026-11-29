// Vending Machines, Food Stalls & Street Vendors for Ambulansya ni Bai

pal({
  k: "#090a0e", // crisp black outline
  w: "#f2f4f8", // crisp white
  s: "#7b8496", // steel light
  S: "#4a505e", // steel dark
  d: "#1d222e", // dark metal / shadow
  r: "#e03848", // vivid red
  R: "#9e202c", // dark red
  o: "#ff8c2e", // warm orange / embers
  y: "#ffd859", // bright yellow / gold
  b: "#388bff", // blue
  c: "#5ce1ff", // cyan glass / glow
  g: "#59bf52", // green
  p: "#ff6ea8", // pink
  n: "#b88a58", // wood light
  N: "#7a5632", // wood dark
  f: "#f4c29f", // skin tone
  F: "#cf936e", // skin shade
});

// 1. Cold Drinks Vending Machine (16x24)
sprite("vending_drinks", { w: 16, h: 24 },
  rect(2, 1, 12, 21, "b"),
  box(1, 0, 14, 23, "k"),
  hline(2, 1, 12, "c"),
  // Glowing glass drink window
  rect(3, 3, 8, 11, "d"),
  rect(4, 4, 6, 9, "c"),
  hline(4, 6, 6, "w"), hline(4, 9, 6, "w"),
  hline(5, 5, 2, "r"), hline(8, 5, 2, "b"),
  hline(5, 8, 2, "g"), hline(8, 8, 2, "y"),
  // Keypad & coin slot
  rect(12, 4, 2, 8, "S"),
  hline(12, 6, 2, "y"), hline(12, 8, 2, "r"),
  // Dispenser flap
  rect(3, 16, 10, 4, "d"),
  box(3, 16, 10, 4, "k")
);

// 2. Snacks Vending Machine (16x24)
sprite("vending_snacks", { w: 16, h: 24 },
  rect(2, 1, 12, 21, "r"),
  box(1, 0, 14, 23, "k"),
  hline(2, 1, 12, "y"),
  // Dark snack glass window
  rect(3, 3, 8, 11, "d"),
  rect(4, 4, 6, 9, "S"),
  hline(4, 6, 6, "d"), hline(4, 9, 6, "d"),
  hline(5, 5, 2, "y"), hline(8, 5, 2, "o"),
  hline(5, 8, 2, "p"), hline(8, 8, 2, "w"),
  // Keypad
  rect(12, 4, 2, 8, "d"),
  hline(12, 6, 2, "c"), hline(12, 8, 2, "y"),
  // Dispenser flap
  rect(3, 16, 10, 4, "d"),
  box(3, 16, 10, 4, "k")
);

// 3. Street BBQ / Grill Food Stall (32x26)
sprite("food_stall_bbq", { w: 32, h: 26 },
  // Cart wheels
  circ(7, 23, 2, "k"), circ(24, 23, 2, "k"),
  // Wooden cart base
  rect(3, 13, 26, 9, "N"),
  box(2, 12, 28, 11, "k"),
  rect(4, 14, 24, 3, "n"),
  // Grill tray & glowing embers
  rect(5, 10, 14, 3, "d"),
  hline(6, 11, 12, "o"), hline(8, 11, 4, "y"),
  // Skewers & snacks on counter
  hline(20, 11, 6, "r"), hline(21, 10, 4, "y"),
  // Support poles
  vline(3, 7, 6, "S"), vline(28, 7, 6, "S"),
  // Striped orange/yellow awning
  rect(1, 2, 30, 6, "o"),
  box(0, 1, 32, 8, "k"),
  rect(4, 2, 4, 6, "y"), rect(12, 2, 4, 6, "y"), rect(20, 2, 4, 6, "y"), rect(28, 2, 3, 6, "y"),
  hline(1, 7, 30, "R")
);

// 4. Cold Drinks & Halo-Halo Food Stall (32x26)
sprite("food_stall_drinks", { w: 32, h: 26 },
  // Kiosk base
  rect(3, 13, 26, 11, "w"),
  box(2, 12, 28, 13, "k"),
  rect(3, 13, 26, 3, "c"),
  // Menu board on front
  rect(8, 17, 16, 5, "d"),
  hline(10, 19, 5, "y"), hline(17, 19, 5, "p"),
  // Drink jars & cups on counter
  rect(6, 8, 4, 4, "p"), rect(12, 8, 4, 4, "y"), rect(18, 8, 4, 4, "c"), rect(24, 9, 3, 3, "g"),
  // Support poles
  vline(3, 7, 6, "S"), vline(28, 7, 6, "S"),
  // Striped pink/white awning
  rect(1, 2, 30, 6, "p"),
  box(0, 1, 32, 8, "k"),
  rect(4, 2, 4, 6, "w"), rect(12, 2, 4, 6, "w"), rect(20, 2, 4, 6, "w"), rect(28, 2, 3, 6, "w"),
  hline(1, 7, 30, "r")
);

// 5. Street Vendor - Cook (14x20)
sprite("vendor_cook", { w: 14, h: 20, outline: "k" },
  // Cap
  rect(4, 1, 6, 2, "r"), hline(3, 3, 8, "y"),
  // Head
  rect(4, 3, 6, 5, "f"),
  px(5, 5, "k"), px(8, 5, "k"),
  // Shirt + white apron
  rect(3, 8, 8, 6, "o"),
  rect(4, 9, 6, 5, "w"),
  // Arms + spatula
  rect(1, 9, 2, 4, "f"), rect(11, 9, 2, 4, "f"),
  vline(12, 6, 3, "s"),
  // Pants & shoes
  rect(4, 14, 2, 4, "d"), rect(8, 14, 2, 4, "d")
);

// 6. Street Vendor - Cashier (14x20)
sprite("vendor_cashier", { w: 14, h: 20, outline: "k" },
  // Visor / hair
  rect(4, 1, 6, 2, "c"), hline(3, 3, 8, "b"),
  // Head
  rect(4, 3, 6, 5, "f"),
  px(5, 5, "k"), px(8, 5, "k"),
  // Shirt + pink apron
  rect(3, 8, 8, 6, "w"),
  rect(4, 9, 6, 5, "p"),
  // Arms
  rect(1, 9, 2, 4, "f"), rect(11, 9, 2, 4, "f"),
  // Pants
  rect(4, 14, 2, 4, "b"), rect(8, 14, 2, 4, "b")
);

sheet("street_vendors", ["vending_*", "food_stall_*", "vendor_*"], { pad: 1 });
