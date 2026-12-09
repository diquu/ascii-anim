use std::f64::consts::TAU;

use crate::canvas::{draw_line, fade_glow, shade, Animation, Canvas};

const RAMP: &[u8] = b" .:-=+*#%@";

pub struct Knot {
    w: usize,
    h: usize,
    glow: Vec<f64>,
    t: f64,
}

fn curve(u: f64) -> (f64, f64, f64) {
    (
        u.sin() + 2.0 * (2.0 * u).sin(),
        u.cos() - 2.0 * (2.0 * u).cos(),
        -(3.0 * u).sin(),
    )
}

impl Knot {
    pub fn new(w: usize, h: usize, _seed: u64) -> Self {
        Knot {
            w,
            h,
            glow: vec![0.0; w * h],
            t: 0.0,
        }
    }
}

impl Animation for Knot {
    fn frame(&mut self, dt: f64) -> String {
        self.t += dt;
        let t = self.t;
        let (w, h) = (self.w, self.h);
        fade_glow(&mut self.glow, 0.8f64.powf(dt * 24.0));

        let (ca, sa) = t.sin_cos();
        let (cb, sb) = (t * 2.0).sin_cos();
        let mut prev: Option<(f64, f64, f64)> = None;
        let samples = 240;
        for i in 0..=samples {
            let (x, y, z) = curve(i as f64 / samples as f64 * TAU);
            let y1 = y * ca - z * sa;
            let z1 = y * sa + z * ca;
            let x2 = x * cb + z1 * sb;
            let z2 = -x * sb + z1 * cb;
            let ooz = 1.0 / (z2 * 0.35 + 5.0);
            let px = w as f64 / 2.0 + x2 * ooz * w as f64 * 0.6;
            let py = h as f64 / 2.0 - y1 * ooz * h as f64 * 0.75;
            if let Some((qx, qy, qz)) = prev {
                draw_line(&mut self.glow, w, (qx, qy, qz), (px, py, ooz));
            }
            prev = Some((px, py, ooz));
        }

        let mut canvas = Canvas::new(w, h);
        for y in 0..h {
            for x in 0..w {
                canvas.set(x as i64, y as i64, shade(self.glow[y * w + x], RAMP));
            }
        }
        canvas.render()
    }
}
