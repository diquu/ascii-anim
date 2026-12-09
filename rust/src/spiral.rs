use crate::canvas::{shade, Animation, Canvas};

const RAMP: &[u8] = b" .,-~:;=!*#$@";

pub struct Spiral {
    w: usize,
    h: usize,
    t: f64,
}

impl Spiral {
    pub fn new(w: usize, h: usize, _seed: u64) -> Self {
        Spiral { w, h, t: 0.0 }
    }
}

impl Animation for Spiral {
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
                let v = (r * 0.45 - angle * 2.0 - t * 3.0).sin();
                let fade = (1.0 - r / (h as f64 * 1.2)).max(0.0);
                canvas.set(x as i64, y as i64, shade((v + 1.0) / 2.0 * fade, RAMP));
            }
        }
        canvas.render()
    }
}
