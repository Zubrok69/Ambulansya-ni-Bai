// Pixel-Art Emergency Siren & Headlight Effects (with pxl glow halos)

pal({
  k: "#171921",
  // Red siren ramp
  r: "#d92b3a", R: "#ff5c6c", p: "#ffd6da",
  // Blue siren ramp
  b: "#1f78ff", B: "#5cc4ff", c: "#d9f6ff",
  // Warm white / headlight ramp
  w: "#ffd980", W: "#fff8db",
  // Lightbar housing
  d: "#2b303d", l: "#5c657d",
});

// 1. Red emergency beacon glow (32x32)
sprite("siren_red", { w: 32, h: 32 },
  circ(16, 16, 5, "r"),
  circ(16, 16, 3, "R"),
  circ(16, 16, 1, "p"),
  glow("rRp", { r: 10, strength: 0.9 })
);

// 2. Blue emergency beacon glow (32x32)
sprite("siren_blue", { w: 32, h: 32 },
  circ(16, 16, 5, "b"),
  circ(16, 16, 3, "B"),
  circ(16, 16, 1, "c"),
  glow("bBc", { r: 10, strength: 0.9 })
);

// 3. Roof lightbar frame 0 (Red ON left, Blue dim right)
sprite("siren_bar_0", { w: 28, h: 12 },
  rect(4, 4, 20, 4, "d"), box(4, 4, 20, 4, "k"),
  rect(5, 5, 7, 2, "R"), rect(7, 5, 3, 2, "p"),
  rect(12, 5, 4, 2, "l"),
  rect(16, 5, 7, 2, "b"),
  glow("Rp", { r: 4, strength: 0.85 })
);

// 4. Roof lightbar frame 1 (Red dim left, Blue ON right)
sprite("siren_bar_1", { w: 28, h: 12 },
  rect(4, 4, 20, 4, "d"), box(4, 4, 20, 4, "k"),
  rect(5, 5, 7, 2, "r"),
  rect(12, 5, 4, 2, "l"),
  rect(16, 5, 7, 2, "B"), rect(18, 5, 3, 2, "c"),
  glow("Bc", { r: 4, strength: 0.85 })
);

// 5. Headlight beam cone (32x32, pointing UP -Y)
sprite("siren_headlight", { w: 32, h: 32 },
  poly([13, 28, 19, 28, 26, 4, 6, 4], "w"),
  poly([14, 28, 18, 28, 22, 10, 10, 10], "W"),
  glow("wW", { r: 6, strength: 0.55 })
);

sheet("siren_lights", ["siren_*"], { pad: 2 });
