use crate::canvas::{shade, Animation, Canvas};

pub struct Wave {
    w: usize,
    h: usize,
    t: f64,
}

impl Wave {
    pub fn new(w: usize, h: usize, _seed: u64) -> Self {
        Wave { w, h, t: 0.0 }
    }
}

impl Animation for Wave {
    fn frame(&mut self, dt: f64) -> String {
        self.t += dt;
        let mut canvas = Canvas::new(self.w, self.h);
        for x in 0..self.w {
            let level_f = self.h as f64 / 2.0
                + (x as f64 * 0.35 - self.t * 3.0).sin() * self.h as f64 * 0.28
                + (x as f64 * 0.11 + self.t * 1.7).sin() * self.h as f64 * 0.12;
            let level = (level_f as i64).clamp(0, self.h as i64 - 1) as usize;
            for y in level..self.h {
                let depth = (y - level) as f64 / ((self.h - level).max(1)) as f64;
                canvas.set(x as i64, y as i64, shade(1.0 - depth * 0.7, b" .:-=+*#%@"));
            }
            canvas.set(x as i64, level as i64, b'@');
        }
        canvas.render()
    }
}
