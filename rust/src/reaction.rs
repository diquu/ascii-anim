use crate::canvas::{shade, Animation, Canvas};
use crate::rng::Rng;

const RAMP: &[u8] = b" .:-=+*#%@";
const STEP: f64 = 1.0 / 15.0;
const FEED: f64 = 0.055;
const KILL: f64 = 0.062;
const DA: f64 = 1.0;
const DB: f64 = 0.5;

pub struct Reaction {
    w: usize,
    h: usize,
    a: Vec<f64>,
    b: Vec<f64>,
    acc: f64,
}

impl Reaction {
    pub fn new(w: usize, h: usize, seed: u64) -> Self {
        let mut rng = Rng::new_seeded(seed);
        let mut b = vec![0.0; w * h];
        let seeds = (w * h / 400).max(4);
        for _ in 0..seeds {
            let cx = (rng.next() * w as f64) as isize;
            let cy = (rng.next() * h as f64) as isize;
            for dy in -2..=2 {
                for dx in -2..=2 {
                    let x = (cx + dx).rem_euclid(w as isize) as usize;
                    let y = (cy + dy).rem_euclid(h as isize) as usize;
                    b[y * w + x] = 1.0;
                }
            }
        }
        Reaction {
            w,
            h,
            a: vec![1.0; w * h],
            b,
            acc: 0.0,
        }
    }

    fn step(&mut self) {
        let (w, h) = (self.w, self.h);
        let mut na = vec![0.0; w * h];
        let mut nb = vec![0.0; w * h];
        for y in 0..h {
            let up = (y + h - 1) % h;
            let down = (y + 1) % h;
            for x in 0..w {
                let left = (x + w - 1) % w;
                let right = (x + 1) % w;
                let av = self.a[y * w + x];
                let bv = self.b[y * w + x];
                let la = 0.2
                    * (self.a[up * w + x]
                        + self.a[down * w + x]
                        + self.a[y * w + left]
                        + self.a[y * w + right])
                    + 0.05
                        * (self.a[up * w + left]
                            + self.a[up * w + right]
                            + self.a[down * w + left]
                            + self.a[down * w + right])
                    - av;
                let lb = 0.2
                    * (self.b[up * w + x]
                        + self.b[down * w + x]
                        + self.b[y * w + left]
                        + self.b[y * w + right])
                    + 0.05
                        * (self.b[up * w + left]
                            + self.b[up * w + right]
                            + self.b[down * w + left]
                            + self.b[down * w + right])
                    - bv;
                let reaction = av * bv * bv;
                na[y * w + x] = (av + (DA * la - reaction + FEED * (1.0 - av))).clamp(0.0, 1.0);
                nb[y * w + x] = (bv + (DB * lb + reaction - (KILL + FEED) * bv)).clamp(0.0, 1.0);
            }
        }
        self.a = na;
        self.b = nb;
    }
}

impl Animation for Reaction {
    fn frame(&mut self, dt: f64) -> String {
        self.acc += dt;
        while self.acc >= STEP {
            self.step();
            self.acc -= STEP;
        }
        let mut canvas = Canvas::new(self.w, self.h);
        for y in 0..self.h {
            for x in 0..self.w {
                canvas.set(
                    x as i64,
                    y as i64,
                    shade(self.b[y * self.w + x] * 2.2, RAMP),
                );
            }
        }
        canvas.render()
    }
}
