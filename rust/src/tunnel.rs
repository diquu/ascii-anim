use crate::canvas::{shade, Animation, Canvas};

const RAMP: &[u8] = b" .,-~:;=!*#$@";

pub struct Tunnel {
    w: usize,
    h: usize,
    t: f64,
}

impl Tunnel {
    pub fn new(w: usize, h: usize, _seed: u64) -> Self {
        Tunnel { w, h, t: 0.0 }
    }
}

impl Animation for Tunnel {
    fn frame(&mut self, dt: f64) -> String {
        self.t += dt;
        let t = self.t;
        let (w, h) = (self.w, self.h);
        let (cx, cy) = (w as f64 / 2.0, h as f64 / 2.0);
        let mut canvas = Canvas::new(w, h);
        for y in 0..h {
            let dy = (y as f64 - cy) * 2.0;
            for x in 0..w {
                let dx = x as f64 - cx;
                let r = (dx * dx + dy * dy).sqrt();
                let angle = dy.atan2(dx);
                let z = 30.0 / (r + 1.0);
                let ring = (z * 1.4 - t * 4.0).sin();
                let twist = (angle * 6.0 + z * 0.6 + t * 2.0).cos();
                let v = (ring * 0.6 + twist * 0.4 + 1.0) / 2.0;
                let near = (r / (h as f64 * 0.9)).min(1.0);
                canvas.set(x as i64, y as i64, shade(v * (0.35 + 0.65 * near), RAMP));
            }
        }
        canvas.render()
    }
}
