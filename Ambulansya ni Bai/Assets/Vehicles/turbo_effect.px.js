// Animated Pixel-Art Turbo Exhaust Flame (4-frame loop, top-down)
// Oriented pointing down (+Y) so Amb::draw aligns it behind the ambulance with angle + 90 deg.

pal({
  b: "#1d7fe8", // deep plasma blue outer
  c: "#37d7ff", // vivid turbo cyan
  C: "#a8f4ff", // bright electric cyan
  w: "#ffffff", // white-hot core
  y: "#ffd866", // hot spark
});

anim("turbo_flame", { w: 18, h: 26, fps: 16 },
  // Shared base (exhaust nozzle glow)
  rect(6, 0, 6, 3, "C"),
  rect(7, 0, 4, 2, "w"),

  // Frame 0: Long sharp jet + left spark
  frame(
    poly([5, 2, 13, 2, 11, 14, 9, 21, 7, 14], "b"),
    poly([6, 2, 12, 2, 10, 12, 9, 17, 8, 12], "c"),
    poly([7, 2, 11, 2, 10, 8, 9, 12, 8, 8], "C"),
    rect(8, 2, 2, 5, "w"),
    px(4, 15, "y"), px(4, 16, "c"),
    px(13, 12, "C")
  ),

  // Frame 1: Wide pulse + double tail tip
  frame(
    poly([4, 2, 14, 2, 12, 15, 9, 23, 6, 15], "b"),
    poly([5, 2, 13, 2, 11, 13, 9, 19, 7, 13], "c"),
    poly([7, 2, 11, 2, 10, 10, 9, 14, 8, 10], "C"),
    rect(8, 2, 2, 6, "w"),
    px(13, 18, "y"), px(13, 19, "c"),
    px(5, 19, "C")
  ),

  // Frame 2: Tighter high-velocity spike + trailing sparks
  frame(
    poly([5, 2, 13, 2, 10, 16, 9, 25, 8, 16], "b"),
    poly([6, 2, 12, 2, 10, 14, 9, 20, 8, 14], "c"),
    poly([7, 2, 11, 2, 10, 9, 9, 13, 8, 9], "C"),
    rect(8, 2, 2, 5, "w"),
    px(6, 21, "y"), px(12, 15, "y"),
    px(9, 25, "c")
  ),

  // Frame 3: Mid flare + right spark
  frame(
    poly([4, 2, 14, 2, 12, 13, 9, 20, 6, 13], "b"),
    poly([6, 2, 12, 2, 11, 11, 9, 16, 7, 11], "c"),
    poly([7, 2, 11, 2, 10, 8, 9, 11, 8, 8], "C"),
    rect(8, 2, 2, 4, "w"),
    px(14, 14, "y"), px(14, 15, "c"),
    px(4, 11, "C")
  )
);

sheet("turbo_effect", ["turbo_flame"], { pad: 1 });
