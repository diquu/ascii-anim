pub trait Animation {
    fn frame(&mut self, dt: f64) -> String;
}

pub struct Canvas {
    w: usize,
    h: usize,
    cells: Vec<u8>,
}

impl Canvas {
    pub fn new(w: usize, h: usize) -> Self {
        Canvas { w, h, cells: vec![b' '; w * h] }
    }

    pub fn set(&mut self, x: i64, y: i64, ch: u8) {
        if x >= 0 && y >= 0 && (x as usize) < self.w && (y as usize) < self.h {
            self.cells[y as usize * self.w + x as usize] = ch;
        }
    }

    pub fn render(&self) -> String {
        let mut out = String::with_capacity((self.w + 1) * self.h);
        for y in 0..self.h {
            for x in 0..self.w {
                out.push(self.cells[y * self.w + x] as char);
            }
            if y + 1 < self.h {
                out.push('\n');
            }
        }
        out
    }
}

pub fn shade(value: f64, ramp: &[u8]) -> u8 {
    let i = (value.clamp(0.0, 1.0) * (ramp.len() - 1) as f64) as usize;
    ramp[i.min(ramp.len() - 1)]
}
