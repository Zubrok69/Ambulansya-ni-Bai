// Pixel-Art Speedometer UI (Dial + Rotating Needle)
// Reference: circular dark dial, gray bezel, white pixel digits 0-6, x10 KM/H inset, red needle

pal({
  k: "#090a0e", // crisp black outline & dial
  d: "#14161d", // inner dial dark
  g: "#5c626e", // metallic bezel gray
  G: "#858d9c", // bezel highlight
  i: "#3c404a", // bottom inset box
  w: "#f2f4f8", // crisp white numerals & text
  r: "#e61919", // bright red needle
  R: "#ff4747", // needle highlight
});

// 1. Speedometer Dial (48x48)
sprite("speedo_dial", { w: 48, h: 48 },
  // Outer black border + metallic gray bezel + dark dial face
  circ(24, 24, 23, "k"),
  circ(24, 24, 21, "g"),
  circ(24, 24, 19, "k"),
  // Subtle top-left bezel sheen
  clip([0, 0, 24, 24], ring(24, 24, 21, "G")),
  // Bottom inset plate for x10 KM/H
  rect(17, 29, 14, 14, "i"),
  hline(17, 29, 14, "g"),
  // "x10"
  px(19, 31, "w"), px(21, 31, "w"), px(20, 32, "w"), px(19, 33, "w"), px(21, 33, "w"),
  vline(23, 31, 3, "w"),
  rect(25, 31, 3, 3, "w"), px(26, 32, "i"),
  // "KM"
  vline(19, 35, 3, "w"), px(20, 36, "w"), px(21, 35, "w"), px(21, 37, "w"),
  vline(23, 35, 3, "w"), px(24, 35, "w"), vline(25, 35, 3, "w"), px(26, 35, "w"), vline(27, 35, 3, "w"),
  // "H"
  vline(22, 39, 3, "w"), px(23, 40, "w"), vline(24, 39, 3, "w"),

  // Crisp 3x5 pixel numerals around the dial: 0, 1, 2, 3, 4, 5, 6
  // '0' at bottom-left (11, 33)
  grid(11, 33, `
    www
    w.w
    w.w
    w.w
    www
  `),
  // '1' at mid-left (7, 21)
  grid(7, 21, `
    .w.
    ww.
    .w.
    .w.
    www
  `),
  // '2' at top-left (12, 10)
  grid(12, 10, `
    www
    ..w
    www
    w..
    www
  `),
  // '3' at top-center (22, 6)
  grid(22, 6, `
    www
    ..w
    www
    ..w
    www
  `),
  // '4' at top-right (33, 10)
  grid(33, 10, `
    w.w
    w.w
    www
    ..w
    ..w
  `),
  // '5' at mid-right (37, 21)
  grid(37, 21, `
    www
    w..
    www
    ..w
    www
  `),
  // '6' at bottom-right (34, 33)
  grid(34, 33, `
    www
    w..
    www
    w.w
    www
  `)
);

// 2. Rotating Red Needle + Hub (48x48, pointing straight UP at 0 deg)
sprite("speedo_needle", { w: 48, h: 48 },
  line(24, 24, 24, 11, "r", 2),
  vline(24, 12, 11, "R"),
  circ(24, 24, 3, "r"),
  circ(24, 24, 1, "R")
);

sheet("speedometer", ["speedo_*"], { pad: 1 });
