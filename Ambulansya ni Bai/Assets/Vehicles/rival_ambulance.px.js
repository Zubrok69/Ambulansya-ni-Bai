// Rival Dispatch Ambulance ("Unit 04 - Metro Swift")
// Top-down vertical orientation: front points UP (-Y), matching Bai.png

pal({
  k: "#14161f", // Crisp dark outline
  // Charcoal / slate body ramp
  d: "#272c3a",
  m: "#3c4356",
  l: "#59637d",
  h: "#7c87a6",
  // Amber / gold rival livery ramp
  O: "#b85814",
  o: "#eb891e",
  y: "#ffc33b",
  Y: "#fff0a8",
  // Tinted windshield ramp
  B: "#1d3852",
  b: "#356894",
  c: "#69abd6",
  C: "#c4ecff",
  // Crimson cross & tail lights
  R: "#8f1d2c",
  r: "#e03444",
  // Tires & metal
  t: "#1e222b",
  g: "#9da8bf",
  w: "#f2f5fa",
});

ramps("kdmlh", "kOoyY", "kBbcC", "kRr");

// Full width 32px, mx: true mirrors left half (0..15) to right half (16..31), +1px outline = 34x62
sprite("rival_ambulance", { w: 32, h: 60, mx: true, outline: "k" },
  // Rear bumper & wheels
  rect(2, 53, 2, 5, "t"),
  rect(3, 54, 1, 3, "m"),
  rect(4, 57, 12, 2, "g"),

  // Main rear ambulance box (charcoal roof + amber side livery)
  rect(4, 24, 12, 33, "m"),
  rect(4, 24, 3, 33, "o"),          // Amber side stripe
  rect(4, 24, 1, 33, "O"),          // Shaded outer edge
  rect(7, 25, 9, 31, "h"),          // Raised roof panel (top-left lit)
  rect(7, 25, 1, 31, "w"),          // Crisp white pin-stripe
  rect(15, 25, 1, 31, "l"),         // Center roof seam

  // Side strobe pods (amber/red)
  rect(2, 29, 2, 4, "o"),
  px(2, 30, "y"),
  rect(2, 38, 2, 4, "r"),
  px(2, 39, "Y"),
  rect(2, 47, 2, 4, "o"),
  px(2, 48, "y"),

  // Rear tail lights
  rect(5, 56, 3, 1, "r"),
  rect(8, 56, 2, 1, "y"),

  // Roof medical cross (amber-gold on dark inset)
  rect(13, 37, 3, 9, "O"),
  rect(11, 40, 5, 3, "O"),
  rect(14, 38, 2, 7, "y"),
  rect(12, 41, 4, 1, "y"),
  rect(14, 38, 2, 1, "Y"),

  // Roof lightbar housing (between cab and box)
  rect(4, 20, 12, 4, "d"),
  rect(5, 21, 9, 2, "o"),
  rect(6, 21, 5, 2, "y"),
  rect(7, 21, 2, 1, "Y"),
  rect(14, 21, 2, 2, "g"),

  // Cab & hood (tapered front)
  rect(4, 7, 12, 13, "m"),
  rect(5, 3, 11, 4, "l"),
  rect(7, 1, 9, 2, "h"),
  rect(5, 4, 2, 3, "o"),            // Hood amber racing accent
  rect(13, 2, 3, 4, "d"),           // Center hood intake

  // Headlights (2px wide so no orphan pixels)
  rect(6, 2, 2, 2, "Y"),
  rect(6, 2, 2, 1, "w"),

  // Side mirrors
  rect(2, 14, 2, 3, "d"),
  px(2, 15, "g"),

  // Curved tinted windshield
  rect(6, 10, 10, 9, "B"),
  rect(7, 11, 9, 7, "b"),
  rect(8, 12, 8, 4, "c"),
  rect(9, 12, 3, 2, "C"),           // Specular highlight
  rect(10, 9, 6, 1, "k")            // Windshield top trim
);

// Directional top-left lighting pass (applied after mirror, crisp solid shadow on right roof)
sprite("rival_ambulance_lit", { base: "rival_ambulance" },
  rect(23, 25, 2, 31, "l"),
  rect(24, 25, 1, 31, "m")
);

sheet("rival_sheet", ["rival_ambulance"], { pad: 2 });
