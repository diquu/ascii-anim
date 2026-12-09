use std::f64::consts::PI;

use crate::canvas::{shade, Animation, Canvas};

const RAMP: &[u8] = b" .:-=+*#%@";

pub struct Helix {
    w: usize,
    h: usize,
    t: f64,
}

impl Helix {
    pub fn new(w: usize, h: usize, _seed: u64) -> Self {
        Helix { w, h, t: 0.0 }
    }
}

impl Animation for Helix {
    fn frame(&mut self, dt: f64) -> String {
        self.t += dt;
        let t = self.t;
        let (w, h) = (self.w, self.h);
        let cx = w as f64 / 2.0;
        let amp = w as f64 * 0.17;
        let mut canvas = Canvas::new(w, h);
        for y in 0..h {
            let p = y as f64 * 0.35 - t * 3.0;
            let xa = (cx + p.cos() * amp) as i64;
            let xb = (cx + (p + PI).cos() * amp) as i64;
            let za = p.sin();
            let zb = -za;
            if y % 2 == 0 {
                let (lo, hi) = if xa < xb { (xa, xb) } else { (xb, xa) };
                for x in lo + 1..hi {
                    canvas.set(x, y as i64, shade(0.2, RAMP));
                }
            }
            let (near, far) = if za >= zb {
                ((xa, za), (xb, zb))
            } else {
                ((xb, zb), (xa, za))
            };
            for (x, z) in [far, near] {
                canvas.set(x, y as i64, shade(0.5 + z * 0.5, RAMP));
            }
        }
        canvas.render()
    }
}
