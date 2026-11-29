// Ambulansya ni Bai — Start Countdown Sprites (3, 2, 1, GO!)

pal({
  k: "#12101d", // outline black
  R: "#8f1d2c", // deep red shadow
  r: "#ff4252", // bright red (3)
  O: "#9e4f1e", // deep amber shadow
  y: "#ffd04d", // bright gold (2)
  B: "#1d4b8f", // deep blue shadow
  c: "#66e3ff", // bright cyan (1)
  G: "#1e6e48", // deep green shadow
  g: "#59eb87", // bright go-green (GO!)
  W: "#ffffff"  // highlight white
})

ramps("kRrW", "kOyW", "kBcW", "kGgW")

sprite("cd_3", { w: 24, h: 32, outline: "k" },
  text(12, 4, "3", "r", { scale: 5, align: "c", shadow: "R" }),
  light([0, 0, 24, 10], 1, 0.5)
)

sprite("cd_2", { w: 24, h: 32, outline: "k" },
  text(12, 4, "2", "y", { scale: 5, align: "c", shadow: "O" }),
  light([0, 0, 24, 10], 1, 0.5)
)

sprite("cd_1", { w: 24, h: 32, outline: "k" },
  text(12, 4, "1", "c", { scale: 5, align: "c", shadow: "B" }),
  light([0, 0, 24, 10], 1, 0.5)
)

sprite("cd_go", { w: 66, h: 32, outline: "k" },
  text(33, 4, "GO!", "g", { scale: 5, align: "c", shadow: "G" }),
  light([0, 0, 66, 10], 1, 0.5)
)

sheet("countdown_kit", ["cd_3", "cd_2", "cd_1", "cd_go"], { pad: 2 })
