use crate::canvas::{shade, Animation, Canvas};
use crate::rng::Rng;

const RAMP: &[u8] = b" .:-=+*#%@";
const STEP: f64 = 1.0 / 30.0;

pub struct Fire {
    w: usize,
    h: usize,
    heat: Vec<f64>,
    acc: f64,
    rng: Rng,
}

impl Fire {
    pub fn new(w: usize, h: usize, seed: u64) -> Self {
        Fire {
            w,
            h,
            heat: vec![0.0; w * h],
            acc: 0.0,
            rng: Rng::new_seeded(seed),
        }
    }

    fn step(&mut self) {
        let (w, h) = (self.w, self.h);
        for x in 0..w {
            let seed = self.rng.next().sqrt();
            self.heat[(h - 1) * w + x] = seed;
        }
        for y in (0..h - 1).rev() {
            for x in 0..w {
                let left = self.heat[(y + 1) * w + (x + w - 1) % w];
                let mid = self.heat[(y + 1) * w + x];
                let right = self.heat[(y + 1) * w + (x + 1) % w];
                let v = (left + mid + right) / 3.0 - 0.045;
                self.heat[y * w + x] = v.max(0.0);
            }
        }
    }

    fn draw(&self) -> String {
        let (w, h) = (self.w, self.h);
        let mut canvas = Canvas::new(w, h);
        for y in 0..h {
            for x in 0..w {
                canvas.set(x as i64, y as i64, shade(self.heat[y * w + x], RAMP));
            }
        }
        canvas.render()
    }
}

impl Animation for Fire {
    fn frame(&mut self, dt: f64) -> String {
        self.acc += dt;
        while self.acc >= STEP {
            self.step();
            self.acc -= STEP;
        }
        self.draw()
    }
}
