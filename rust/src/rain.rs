use crate::canvas::{shade, Animation, Canvas};
use crate::rng::Rng;

const RAMP: &[u8] = b" .:-=+*#%@";
const STEP: f64 = 1.0 / 30.0;

pub struct Rain {
    w: usize,
    h: usize,
    heat: Vec<f64>,
    head: Vec<f64>,
    speed: Vec<f64>,
    acc: f64,
    rng: Rng,
}

impl Rain {
    pub fn new(w: usize, h: usize, seed: u64) -> Self {
        let mut rng = Rng::new_seeded(seed);
        let mut head = Vec::with_capacity(w);
        let mut speed = Vec::with_capacity(w);
        for _ in 0..w {
            head.push(rng.next() * h as f64 - h as f64);
            speed.push(8.0 + rng.next() * 12.0);
        }
        Rain {
            w,
            h,
            heat: vec![0.0; w * h],
            head,
            speed,
            acc: 0.0,
            rng,
        }
    }

    fn step(&mut self, dt: f64) {
        let (w, h) = (self.w, self.h);
        for x in 0..w {
            for y in 0..h {
                self.heat[y * w + x] *= 0.94;
            }
            self.head[x] += self.speed[x] * dt;
            let y = self.head[x];
            if y >= 0.0 && y < h as f64 {
                self.heat[y as usize * w + x] = 1.0;
            }
            if y > h as f64 + 6.0 {
                self.head[x] = self.rng.next() * 16.0 - 20.0;
                self.speed[x] = 8.0 + self.rng.next() * 12.0;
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

impl Animation for Rain {
    fn frame(&mut self, dt: f64) -> String {
        self.acc += dt;
        while self.acc >= STEP {
            self.step(STEP);
            self.acc -= STEP;
        }
        self.draw()
    }
}
