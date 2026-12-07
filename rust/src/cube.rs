use crate::canvas::{shade, Animation, Canvas};

const RAMP: &[u8] = b" .:-=+*#%@";
const CORNERS: [(f64, f64, f64); 8] = [
    (-1.0, -1.0, -1.0),
    (1.0, -1.0, -1.0),
    (1.0, 1.0, -1.0),
    (-1.0, 1.0, -1.0),
    (-1.0, -1.0, 1.0),
    (1.0, -1.0, 1.0),
    (1.0, 1.0, 1.0),
    (-1.0, 1.0, 1.0),
];
const EDGES: [(usize, usize); 12] = [
    (0, 1),
    (1, 2),
    (2, 3),
    (3, 0),
    (4, 5),
    (5, 6),
    (6, 7),
    (7, 4),
    (0, 4),
    (1, 5),
    (2, 6),
    (3, 7),
];

pub struct Cube {
    w: usize,
    h: usize,
    glow: Vec<f64>,
    t: f64,
}

impl Cube {
    pub fn new(w: usize, h: usize) -> Self {
        Cube { w, h, glow: vec![0.0; w * h], t: 0.0 }
    }

    fn line(&mut self, x0: f64, y0: f64, z0: f64, x1: f64, y1: f64, z1: f64) {
        let steps = ((x1 - x0).abs().max((y1 - y0).abs()) as usize) + 1;
        for i in 0..=steps {
            let u = i as f64 / steps as f64;
            self.add(
                (x0 + (x1 - x0) * u) as i64,
                (y0 + (y1 - y0) * u) as i64,
                0.3 + z0 + (z1 - z0) * u,
            );
        }
    }

    fn add(&mut self, x: i64, y: i64, value: f64) {
        if x >= 0 && y >= 0 && (x as usize) < self.w && (y as usize) < self.h {
            let idx = y as usize * self.w + x as usize;
            self.glow[idx] = (self.glow[idx] + value).min(1.0);
        }
    }
}

impl Animation for Cube {
    fn frame(&mut self, dt: f64) -> String {
        self.t += dt;
        let t = self.t;
        let (w, h) = (self.w, self.h);
        let fade = 0.8f64.powf(dt * 24.0);
        for g in self.glow.iter_mut() {
            *g *= fade;
        }

        let (sin_a, cos_a) = t.sin_cos();
        let (sin_b, cos_b) = (t * 0.7).sin_cos();
        let mut projected = [(0.0f64, 0.0f64, 0.0f64); 8];
        for (i, (x, y, z)) in CORNERS.iter().enumerate() {
            let y1 = y * cos_a - z * sin_a;
            let z1 = y * sin_a + z * cos_a;
            let x2 = x * cos_b + z1 * sin_b;
            let z2 = -x * sin_b + z1 * cos_b;
            let ooz = 1.0 / (z2 + 4.0);
            projected[i] = (
                w as f64 / 2.0 + x2 * ooz * w as f64 * 0.5,
                h as f64 / 2.0 - y1 * ooz * h as f64 * 0.8,
                ooz,
            );
        }

        for (a, b) in EDGES {
            let (x0, y0, z0) = projected[a];
            let (x1, y1, z1) = projected[b];
            self.line(x0, y0, z0, x1, y1, z1);
        }

        for (px, py, _) in projected {
            self.add(px as i64, py as i64, 1.0);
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
