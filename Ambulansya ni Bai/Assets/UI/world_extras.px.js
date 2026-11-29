pal({
  k: "#12101d",
  D: "#202236",
  M: "#383d5b",
  G: "#5c6487",
  w: "#eef2fa",
  W: "#ffffff",
  B: "#164e87",
  b: "#1d6cb5",
  c: "#3ca7e8",
  C: "#8fe3ff",
  R: "#8f1d2c",
  r: "#e03546",
  O: "#b84a18",
  o: "#ff7a29",
  y: "#ffd04d",
  Y: "#fff3a8",
  e: "#3bd176"
})

// 1. Animated Ocean Water & Surf Waves (4 frames, 48x48 tiled)
for (let f = 0; f < 4; f++) {
  sprite("ocean_wave_" + f, { w: 48, h: 48 }, (ctx) => {
    ctx.rect(0, 0, 48, 48, "B")
    ctx.rect(0, 0, 48, 12, "b")
    const shift = f * 12
    // Surf foam along top seawall edge
    const foamY = 3 + ((f % 2 === 0) ? 0 : 1)
    ctx.hline(0, foamY, 48, "c")
    for (let x = 0; x < 48; x += 6) {
      const wx = (x + shift) % 48
      ctx.hline(wx, foamY - 1, 4, "C")
      ctx.hline(wx + 1, foamY - 2, 2, "W")
    }
    // Animated mid-water wave ripples
    for (let row = 0; row < 3; row++) {
      const y = 16 + row * 11
      const ox = (row * 16 + shift) % 48
      ctx.hline(ox, y, 10, "b")
      ctx.hline((ox + 2) % 48, y, 5, "c")
      ctx.hline((ox + 24) % 48, y + 4, 8, "b")
      ctx.hline((ox + 26) % 48, y + 4, 4, "c")
    }
  })
}

// 2. Construction Cone (2-frame flashing amber light)
sprite("cone_amber_0", { w: 16, h: 16, outline: "k" },
  rect(4, 11, 8, 3, "O"),
  rect(5, 8, 6, 3, "o"),
  rect(6, 5, 4, 3, "w"),
  rect(7, 3, 2, 2, "y")
)
sprite("cone_amber_1", { w: 16, h: 16, outline: "k" },
  rect(4, 11, 8, 3, "O"),
  rect(5, 8, 6, 3, "o"),
  rect(6, 5, 4, 3, "w"),
  rect(6, 2, 4, 3, "Y")
)

// 3. Construction Barricade (2-frame alternating amber lights)
sprite("_barricade_base", { w: 48, h: 18, outline: "k" },
  // Legs
  rect(4, 11, 4, 6, "M"),
  rect(40, 11, 4, 6, "M"),
  // Main striped plank
  rect(2, 5, 44, 7, "y"),
  rect(2, 5, 44, 1, "Y"),
  poly([6, 5, 12, 5, 8, 12, 2, 12], "D"),
  poly([18, 5, 24, 5, 20, 12, 14, 12], "D"),
  poly([30, 5, 36, 5, 32, 12, 26, 12], "D"),
  poly([42, 5, 46, 5, 46, 10, 38, 12], "D")
)
sprite("barricade_0", { base: "_barricade_base" },
  rect(7, 1, 5, 4, "Y"),
  rect(38, 1, 5, 4, "O")
)
sprite("barricade_1", { base: "_barricade_base" },
  rect(7, 1, 5, 4, "O"),
  rect(38, 1, 5, 4, "Y")
)

// 4. Market Overhead Fiesta Banderitas & Wires (using pxl wire())
sprite("_bunting_r", `
  rrrrr
  .rrr.
  ..r..`)
sprite("_bunting_y", `
  yyyyy
  .yyy.
  ..y..`)
sprite("_bunting_c", `
  ccccc
  .ccc.
  ..c..`)
sprite("_bunting_e", `
  eeeee
  .eee.
  ..e..`)
group("_buntings", ["_bunting_r", "_bunting_y", "_bunting_c", "_bunting_e"])

sprite("market_banner", { w: 96, h: 28 },
  wire(0, 3, 96, 3, 10, "k", { hang: "_buntings", every: 9 }),
  wire(0, 8, 96, 8, 8, "D")
)

sheet("world_extras", ["ocean_wave_*", "cone_amber_*", "barricade_*", "market_banner"], { pad: 1 })
