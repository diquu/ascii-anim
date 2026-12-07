use std::f64::consts::TAU;

use crate::canvas::{shade, Animation, Canvas};

const RAMP: &[u8] = b".,-~:;=!*#$@";

pub struct Donut {
    w: usize,
    h: usize,
    t: f64,
}

impl Donut {
    pub fn new(w: usize, h: usize) -> Self {
        Donut { w, h, t: 0.0 }
    }
}

impl Animation for Donut {
    fn frame(&mut self, dt: f64) -> String {
        self.t += dt;
        let t = self.t;
        let (w, h) = (self.w, self.h);
        let mut canvas = Canvas::new(w, h);
        let mut depth = vec![0.0f64; w * h];
        let (sin_a, cos_a) = (t * 1.2).sin_cos();
        let (sin_b, cos_b) = (t * 0.8).sin_cos();
        let (lx, ly, lz) = (-0.45, 0.65, -0.62);

        let mut theta = 0.0;
        while theta < TAU {
            let (st, ct) = theta.sin_cos();
            let mut phi = 0.0;
            while phi < TAU {
                let (sp, cp) = phi.sin_cos();
                let ring = 2.0 + ct;
                let x = ring * cp;
                let y = ring * sp;
                let z = st;

                let y1 = y * cos_a - z * sin_a;
                let z1 = y * sin_a + z * cos_a;
                let x2 = x * cos_b + z1 * sin_b;
                let z2 = -x * sin_b + z1 * cos_b;

                let ooz = 1.0 / (z2 + 5.0);
                let sx = (w as f64 / 2.0 + ooz * x2 * w as f64 * 0.55) as i64;
                let sy = (h as f64 / 2.0 - ooz * y1 * h as f64 * 0.85) as i64;
                if sx >= 0 && sy >= 0 && (sx as usize) < w && (sy as usize) < h {
                    let idx = sy as usize * w + sx as usize;
                    if ooz > depth[idx] {
                        let ny1 = ct * sp * cos_a - st * sin_a;
                        let nz1 = ct * sp * sin_a + st * cos_a;
                        let nx2 = ct * cp * cos_b + nz1 * sin_b;
                        let nz2 = -ct * cp * sin_b + nz1 * cos_b;
                        let lum = nx2 * lx + ny1 * ly + nz2 * lz;
                        canvas.set(sx, sy, shade((lum + 1.0) / 2.0, RAMP));
                        depth[idx] = ooz;
                    }
                }
                phi += 0.03;
            }
            theta += 0.08;
        }
        canvas.render()
    }
}
