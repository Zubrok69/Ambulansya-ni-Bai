// Pixel-Art Race Markers & Waypoint Arrows for Ambulansya ni Bai
// Pickup Zone (cyan), ER Drop-off Zone (emerald), and Waypoint Arrows (+X pointing)

pal({
  k: "#141720", // Crisp dark outline
  // Cyan pickup ramp
  c: "#157ca6",
  C: "#2cd4ff",
  b: "#b8f6ff",
  // Emerald ER drop-off ramp
  g: "#1a8c4e",
  G: "#38e882",
  m: "#c7ffe0",
  // Amber rival ramp
  o: "#b85814",
  O: "#ffa826",
  y: "#fff0a8",
  // Red ER accent & white
  r: "#d92b3a",
  R: "#ff5e6c",
  w: "#f4f7fc",
});

// 1. Pickup Zone Pad (48x48, symmetric)
sprite("pickup_zone", { w: 48, h: 48, mx: true, my: true },
  // Outer corner brackets (top-left quadrant, mirrored 4 ways)
  rect(2, 2, 12, 3, "k"), rect(2, 2, 3, 12, "k"),
  rect(3, 3, 10, 2, "C"), rect(3, 3, 2, 10, "C"),
  rect(3, 3, 6, 1, "b"),  rect(3, 3, 1, 6, "b"),

  // Inner glowing ring
  ring(24, 24, 16, "k"),
  ring(24, 24, 15, "c"),
  ring(24, 24, 14, "C"),
  glow("Cb", { r: 3, strength: 0.45 })
);

sprite("pickup_marker", { base: "pickup_zone" },
  // Center patient/beacon diamond + cross
  rect(19, 22, 10, 4, "k"), rect(22, 19, 4, 10, "k"),
  rect(20, 23, 8, 2, "C"),  rect(23, 20, 2, 8, "C"),
  rect(23, 23, 2, 2, "b")
);

// 2. ER Drop-off Zone Pad (48x48, symmetric)
sprite("dropoff_zone", { w: 48, h: 48, mx: true, my: true },
  // Outer corner brackets
  rect(2, 2, 12, 3, "k"), rect(2, 2, 3, 12, "k"),
  rect(3, 3, 10, 2, "G"), rect(3, 3, 2, 10, "G"),
  rect(3, 3, 6, 1, "m"),  rect(3, 3, 1, 6, "m"),

  // Inner glowing ring
  ring(24, 24, 16, "k"),
  ring(24, 24, 15, "g"),
  ring(24, 24, 14, "G"),
  glow("Gm", { r: 3, strength: 0.45 })
);

sprite("dropoff_marker", { base: "dropoff_zone" },
  // Center Hospital ER Cross (white badge + red cross)
  rect(17, 17, 14, 14, "k"),
  rect(18, 18, 12, 12, "w"),
  rect(22, 19, 4, 10, "r"),
  rect(19, 22, 10, 4, "r"),
  rect(23, 20, 2, 2, "R")
);

// 3. Waypoint Arrow - Pickup (24x24, pointing RIGHT +X, symmetric on Y)
sprite("waypoint_pickup", { w: 22, h: 22, my: true, outline: "k" },
  poly([4, 3, 19, 10, 19, 11, 4, 11], "c"),
  poly([5, 5, 17, 10, 17, 11, 5, 11], "C"),
  poly([7, 7, 15, 10, 15, 11, 7, 11], "b"),
  rect(3, 8, 4, 3, "k")
);

// 4. Waypoint Arrow - ER Drop-off (24x24, pointing RIGHT +X)
sprite("waypoint_dropoff", { base: "waypoint_pickup", swap: { c: "g", C: "G", b: "m" } });

// 5. Waypoint Arrow - Rival Tracker (18x18, pointing RIGHT +X)
sprite("waypoint_rival", { w: 16, h: 16, my: true, outline: "k" },
  poly([3, 2, 14, 7, 14, 8, 3, 8], "o"),
  poly([4, 4, 12, 7, 12, 8, 4, 8], "O"),
  poly([6, 5, 10, 7, 10, 8, 6, 8], "y")
);

sheet("race_markers", ["pickup_marker", "dropoff_marker", "waypoint_pickup", "waypoint_dropoff", "waypoint_rival"], { pad: 2 });
