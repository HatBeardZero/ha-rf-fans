// Enclosure for ESP32 38-pin DevKit (USB-C) + blue CC1101 433 MHz module (SMA).
// Parametric. All values in mm. Print in PLA, no supports needed (print base
// floor-down and lid top-down).
//
// Change `part` to export: "base", "lid", "testplate" or "preview" (all parts laid out).
part = "preview";

$fn = 48;

// Screw tabs for wall/ceiling mounting. Off by default: the case sits flat on a dresser or shelf.
tabs = false;

// ---- ESP32 DevKit (from the seller's listing; verify with the test plate) ----
esp_len    = 51.74;  // board length, USB-C connector overhangs the +X end
esp_w      = 29;     // board width
esp_hole_dx = 47.1;  // along the length: 47.2 and 47.0 in two reference models, 46.7 from my photos
esp_hole_dy = 23.4;  // across the width: 23.2 and 23.6 in the reference models
esp_hole_cx = 0;     // pattern is centred on the board in both reference models (my photo offset was perspective error)
esp_hole_d  = 3.0;   // reference models use 2.6-2.8 mm pins in these holes
usb_over   = 3.5;    // USB-C connector overhang past the board edge
usb_w      = 10;     // cutout width for the USB-C plug
usb_h      = 6;      // cutout height
// ---- CC1101 module ----
cc_len     = 28;      // board length, SMA connector extends past the -X end
cc_w       = 15;
cc_hole_x  = 8;      // two holes flank the SMA, this far in from the SMA end of the board (from photo)
cc_hole_dy = 9.6;    // across the width: 9.5 from the seller dimension photo, 9.8 in the compact reference model
cc_hole_d  = 3;
sma_axis_z = 3.2;    // SMA centre height above the top face of the module board (estimate)
sma_hole_d = 8;      // clearance hole for the SMA barrel

// ---- Case ----
wall       = 2.4;
floor_t    = 2.4;
// The ESP32's pin headers hang DOWN under the board (plastic ~2.7 mm + pins ~6 mm = ~8.7 mm,
// measured from a side photo), so its posts must be taller than that. The CC1101's header points up.
esp_post_h = 10;     // standoff height under the ESP32
cc_post_h  = 5;      // standoff height under the CC1101 (its pin tails are short)
board_t    = 1.6;
head_room  = 22;     // space above the boards for the jumper connectors and wires
gap        = 11;     // space between the two boards for wire bends
margin     = 1;      // clearance around the boards
pilot_d    = 2.2;    // self-tapping M2.5 pilot hole in posts
screw_d    = 3.4;    // M3 clearance in lid
boss_d     = 8;   // screw ear diameter

// derived (inner cavity)
in_x = margin + esp_len + usb_over + margin;     // USB-C pokes toward +X wall
in_y = margin + esp_w + gap + cc_w + margin;
in_z = max(esp_post_h, cc_post_h) + board_t + head_room;
out_x = in_x + 2*wall;
out_y = in_y + 2*wall;
out_z = in_z + floor_t;

// board placement in inner coordinates (origin = inner corner at -X,-Y, floor top)
esp_x0 = margin;                  // board left edge
esp_y0 = margin;
cc_x0  = 0.5;                     // SMA end of the module sits against the -X wall
cc_y0  = margin + esp_w + gap;

module posts() {
  // ESP32 posts at mounting holes
  for (sx=[-1,1], sy=[-1,1])
    translate([esp_x0+esp_len/2+esp_hole_cx+sx*esp_hole_dx/2, esp_y0+esp_w/2+sy*esp_hole_dy/2, 0])
      difference() { cylinder(d=6, h=esp_post_h); translate([0,0,1]) cylinder(d=pilot_d, h=esp_post_h); }
  // CC1101 posts, on the board centreline
  for (sy=[-1,1])
    translate([cc_x0+cc_hole_x, cc_y0+cc_w/2+sy*cc_hole_dy/2, 0])
      difference() { cylinder(d=6, h=cc_post_h); translate([0,0,1]) cylinder(d=pilot_d, h=cc_post_h); }
}

// Screw ears sit OUTSIDE the box corners so they never collide with the boards.
function ear_c(sx,sy) = [sx ? in_x+wall+2.5 : -wall-2.5, sy ? in_y+wall+2.5 : -wall-2.5];
function ear_p(sx,sy) = [sx ? in_x+wall-1 : -wall, sy ? in_y+wall-1 : -wall];
module ear(sx,sy,h) {
  hull() {
    translate(ear_c(sx,sy)) cylinder(d=boss_d, h=h);
    translate([ear_p(sx,sy)[0], ear_p(sx,sy)[1], 0]) cube([1,1,h]);
  }
}

module base() {
  difference() {
    union() {
      difference() {
        translate([-wall,-wall,-floor_t]) cube([out_x, out_y, out_z]);
        translate([0,0,0]) cube([in_x, in_y, in_z+1]);
      }
      for (sx=[0,1], sy=[0,1]) translate([0,0,-floor_t]) ear(sx,sy,out_z);
      posts();
      // mounting tabs on the -Y and +Y walls
      if (tabs) for (s=[0,1])
        translate([in_x/2 - 7, s ? in_y+wall : -wall-10, -floor_t])
          difference() {
            cube([14, 10, 3]);
            translate([7, 5, -1]) cylinder(d=4, h=6);
          }
    }
    // pilot holes in the ears
    for (sx=[0,1], sy=[0,1])
      translate([ear_c(sx,sy)[0], ear_c(sx,sy)[1], in_z-10]) cylinder(d=2.5, h=11);
    // USB-C cutout in +X wall, aligned with the ESP32 board
    translate([in_x-1, esp_y0+esp_w/2-usb_w/2, esp_post_h+board_t-0.5])
      cube([wall+2, usb_w, usb_h]);
    // SMA hole in -X wall, centred on the CC1101 board
    translate([-wall-1, cc_y0+cc_w/2, cc_post_h+board_t+sma_axis_z])
      rotate([0,90,0]) cylinder(d=sma_hole_d, h=wall+2);
  }
}

module lid() {
  difference() {
    union() {
      translate([-wall,-wall,0]) cube([out_x, out_y, 2.4]);
      for (sx=[0,1], sy=[0,1]) ear(sx,sy,2.4);
    }
    for (sx=[0,1], sy=[0,1])
      translate([ear_c(sx,sy)[0], ear_c(sx,sy)[1], -1]) cylinder(d=screw_d, h=5);
    // vent slots over the ESP32
    for (i=[0:4])
      translate([esp_x0+8+i*7, esp_y0+4, -1]) cube([3, esp_w-8, 5]);
  }
}

// Small plate to check hole positions before printing the whole case.
module testplate() {
  difference() {
    translate([0,0,0]) cube([esp_len+8, esp_w+gap+cc_w+8, 2]);
    // ESP32 board outline engraved 0.6 deep
    translate([4+margin, 4+margin, 1.4]) cube([esp_len, esp_w, 1]);
  }
  translate([4,4,0]) {
    for (sx=[-1,1], sy=[-1,1])
      // posts start inside the plate (z=1.2, below the 1.4 engraved floor) so they are never floating
      translate([margin+esp_len/2+esp_hole_cx+sx*esp_hole_dx/2, margin+esp_w/2+sy*esp_hole_dy/2, 1.2])
        difference() { cylinder(d=6, h=4.8); translate([0,0,1.8]) cylinder(d=pilot_d, h=5); }
    for (sy=[-1,1])
      translate([cc_x0+cc_hole_x, cc_y0+cc_w/2+sy*cc_hole_dy/2, 1.2])
        difference() { cylinder(d=6, h=4.8); translate([0,0,1.8]) cylinder(d=pilot_d, h=5); }
  }
}

if (part == "base") base();
else if (part == "lid") lid();
else if (part == "testplate") testplate();
else {
  base();
  translate([0, out_y+20, 2]) lid();
  translate([out_x+20, 0, 0]) testplate();
}
