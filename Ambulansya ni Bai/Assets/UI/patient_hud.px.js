// Pixel-Art Patient Health Bar & Survival Timer HUD

pal({
  k: "#090a0e", // crisp black outline
  d: "#14161f", // dark LCD / slot background
  g: "#4a505e", // slate bezel
  G: "#7b8496", // bezel highlight
  r: "#d92b3a", // red heart / urgent
  R: "#ff5c6c", // red highlight
  w: "#f2f4f8", // crisp white
  y: "#f5c542", // amber/gold clock icon
});

// 1. Health Bar Frame (96x18) with left medical heart badge & recessed bar slot
sprite("hud_health_frame", { w: 96, h: 18 },
  rect(0, 0, 96, 18, "g"), box(0, 0, 96, 18, "k"),
  hline(1, 1, 94, "G"), vline(1, 1, 16, "G"),
  // Heart icon on left (x=3..13, y=4..13)
  rect(4, 5, 3, 2, "R"), rect(9, 5, 3, 2, "R"),
  rect(3, 6, 10, 3, "r"),
  rect(4, 9, 8, 2, "r"),
  rect(5, 11, 6, 2, "r"),
  rect(7, 13, 2, 1, "r"),
  px(5, 6, "w"),
  // Recessed health bar slot (x=16..92, y=4..13)
  rect(16, 4, 76, 10, "d"),
  box(15, 3, 78, 12, "k")
);

// 2. Tintable Health Bar Fill (76x10, white-shaded so SFML setColor tints green/amber/red)
sprite("hud_health_fill", { w: 76, h: 10 },
  rect(0, 0, 76, 10, "w"),
  hline(0, 0, 76, "w"),
  // Subtle vertical segment notches every 12px
  (c) => {
    for (let x = 12; x < 76; x += 12) c.vline(x, 1, 8, "G");
    c.hline(0, 8, 76, "G");
    c.hline(0, 9, 76, "g");
  }
);

// 3. Survival Timer Frame (68x20) with clock icon & dark LCD readout area
sprite("hud_timer_frame", { w: 68, h: 20 },
  rect(0, 0, 68, 20, "g"), box(0, 0, 68, 20, "k"),
  hline(1, 1, 66, "G"), vline(1, 1, 18, "G"),
  // Clock icon on left (x=4..14, y=4..14)
  circ(9, 10, 5, "k"),
  circ(9, 10, 4, "y"),
  circ(9, 10, 3, "d"),
  vline(9, 8, 3, "w"), hline(9, 10, 3, "w"),
  // Dark LCD box (x=17..64, y=3..16)
  rect(17, 3, 47, 14, "d"),
  box(16, 2, 49, 16, "k")
);

// 4. Crisp 5x7 Pixel-Art Digits (0-9) + Colon
const font = {
  "0": ["www","w.w","w.w","w.w","www"],
  "1": [".w.","ww.",".w.",".w.","www"],
  "2": ["www","..w","www","w..","www"],
  "3": ["www","..w","www","..w","www"],
  "4": ["w.w","w.w","www","..w","..w"],
  "5": ["www","w..","www","..w","www"],
  "6": ["www","w..","www","w.w","www"],
  "7": ["www","..w","..w","..w","..w"],
  "8": ["www","w.w","www","w.w","www"],
  "9": ["www","w.w","www","..w","www"],
};

for (const [d, rows] of Object.entries(font)) {
  sprite("digit_" + d, { w: 4, h: 6 }, grid(0, 0, rows.join("\n")));
}
sprite("digit_colon", { w: 2, h: 6 },
  px(0, 1, "w"),
  px(0, 3, "w")
);

sheet("patient_hud", ["hud_*", "digit_*"], { pad: 1 });
