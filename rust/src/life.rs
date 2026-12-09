use crate::canvas::{Animation, Canvas};
use crate::rng::Rng;

const CELL: u8 = b'@';
const STEP: f64 = 1.0 / 12.0;

pub struct Life {
    w: usize,
    h: usize,
    cells: Vec<bool>,
    acc: f64,
    rng: Rng,
}

impl Life {
    pub fn new(w: usize, h: usize, seed: u64) -> Self {
        let mut rng = Rng::new_seeded(seed);
        let mut cells = vec![false; w * h];
        for cell in cells.iter_mut() {
            *cell = rng.next() < 0.28;
        }
        Life {
            w,
            h,
            cells,
            acc: 0.0,
            rng,
        }
    }

    fn seed(&mut self) {
        for cell in self.cells.iter_mut() {
            *cell = self.rng.next() < 0.28;
        }
    }

    fn step(&mut self) {
        let (w, h) = (self.w, self.h);
        let mut next = vec![false; w * h];
        let mut total = 0;
        for y in 0..h {
            for x in 0..w {
                let mut neighbours = 0;
                for dy in [h - 1, 0, 1] {
                    for dx in [w - 1, 0, 1] {
                        if dx == 0 && dy == 0 {
                            continue;
                        }
                        if self.cells[((y + dy) % h) * w + (x + dx) % w] {
                            neighbours += 1;
                        }
                    }
                }
                let alive = self.cells[y * w + x];
                if neighbours == 3 || (alive && neighbours == 2) {
                    next[y * w + x] = true;
                    total += 1;
                }
            }
        }
        self.cells = next;
        if total < w * h / 25 {
            self.seed();
        }
    }
}

impl Animation for Life {
    fn frame(&mut self, dt: f64) -> String {
        self.acc += dt;
        while self.acc >= STEP {
            self.step();
            self.acc -= STEP;
        }
        let mut canvas = Canvas::new(self.w, self.h);
        for y in 0..self.h {
            for x in 0..self.w {
                if self.cells[y * self.w + x] {
                    canvas.set(x as i64, y as i64, CELL);
                }
            }
        }
        canvas.render()
    }
}
