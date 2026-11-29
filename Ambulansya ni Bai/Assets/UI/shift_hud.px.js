// Pixel-Art Scoreboard Tracker & Turbo Boost Meter HUD

pal({
  k: "#090a0e", // crisp black outline
  d: "#14161f", // dark LCD / slot background
  D: "#1e2230", // subtle inner divider
  g: "#4a505e", // slate bezel
  G: "#7b8496", // bezel highlight
  w: "#f2f4f8", // crisp white
  c: "#37d7ff", // turbo cyan
  C: "#9bf0ff", // turbo cyan highlight
  r: "#e03848", // Bai red siren badge
  b: "#388bff", // Bai blue siren badge
  o: "#ff9f2e", // Junaray amber badge
  y: "#ffd559", // gold highlight
});

sprite("hud_scoreboard_frame", { w: 164, h: 20 },
  rect(0, 0, 164, 20, "g"), box(0, 0, 164, 20, "k"),
  hline(1, 1, 162, "G"), vline(1, 1, 18, "G"),
  rect(13, 3, 138, 14, "d"),
  box(12, 2, 140, 16, "k"),
  vline(81, 4, 12, "D"),
  vline(82, 4, 12, "D"),
  rect(3, 5, 7, 10, "k"),
  rect(4, 6, 5, 4, "r"),
  rect(4, 10, 5, 4, "b"),
  hline(5, 7, 2, "w"),
  rect(154, 5, 7, 10, "k"),
  rect(155, 6, 5, 4, "y"),
  rect(155, 10, 5, 4, "o"),
  hline(156, 7, 2, "w")
);

// 2. Turbo Boost Frame (76x16) -> 228x48 at 3x scale
sprite("hud_turbo_frame", { w: 76, h: 16 },
  rect(0, 0, 76, 16, "g"), box(0, 0, 76, 16, "k"),
  hline(1, 1, 74, "G"), vline(1, 1, 14, "G"),
  // Lightning bolt icon on left (x=3..12, y=3..12)
  rect(3, 3, 9, 10, "d"),
  box(2, 2, 11, 12, "k"),
  // Crisp cyan/white lightning bolt
  px(8, 3, "C"), px(7, 4, "C"), px(6, 5, "c"),
  hline(5, 6, 5, "c"),
  hline(6, 7, 4, "C"),
  px(8, 8, "c"), px(7, 9, "c"), px(6, 10, "c"), px(5, 11, "y"),
  // Recessed turbo bar slot (x=16..71, y=4..11 -> 56x8)
  rect(16, 4, 56, 8, "d"),
  box(15, 3, 58, 10, "k")
);

// 3. Tintable Turbo Bar Fill (56x8, white-shaded so SFML setColor tints cyan/gold/gray)
sprite("hud_turbo_fill", { w: 56, h: 8 },
  rect(0, 0, 56, 8, "w"),
  hline(0, 0, 56, "w"),
  (c) => {
    for (let x = 8; x < 56; x += 8) c.vline(x, 1, 6, "G");
    c.hline(0, 6, 56, "G");
    c.hline(0, 7, 56, "g");
  }
);

sheet("shift_hud", ["hud_*"], { pad: 1 });
