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

pub fn add_glow(glow: &mut [f64], w: usize, x: i64, y: i64, value: f64) {
    if x >= 0 && y >= 0 && (x as usize) < w && (y as usize) < glow.len() / w {
        let idx = y as usize * w + x as usize;
        glow[idx] = (glow[idx] + value).min(1.0);
    }
}

pub fn draw_line(glow: &mut [f64], w: usize, x0: f64, y0: f64, z0: f64, x1: f64, y1: f64, z1: f64) {
    let steps = ((x1 - x0).abs().max((y1 - y0).abs()) as usize) + 1;
    for i in 0..=steps {
        let u = i as f64 / steps as f64;
        add_glow(
            glow,
            w,
            (x0 + (x1 - x0) * u) as i64,
            (y0 + (y1 - y0) * u) as i64,
            0.3 + z0 + (z1 - z0) * u,
        );
    }
}

pub fn fade_glow(glow: &mut [f64], factor: f64) {
    for g in glow.iter_mut() {
        *g *= factor;
    }
}
