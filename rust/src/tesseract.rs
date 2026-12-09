use crate::canvas::{add_glow, draw_line, fade_glow, shade, Animation, Canvas};

const RAMP: &[u8] = b" .:-=+*#%@";

pub struct Tesseract {
    w: usize,
    h: usize,
    glow: Vec<f64>,
    vertices: Vec<[f64; 4]>,
    edges: Vec<(usize, usize)>,
    t: f64,
}

impl Tesseract {
    pub fn new(w: usize, h: usize, _seed: u64) -> Self {
        let mut vertices = Vec::with_capacity(16);
        for x in [-1.0, 1.0] {
            for y in [-1.0, 1.0] {
                for z in [-1.0, 1.0] {
                    for w4 in [-1.0, 1.0] {
                        vertices.push([x, y, z, w4]);
                    }
                }
            }
        }
        let mut edges = Vec::new();
        for i in 0..vertices.len() {
            for j in i + 1..vertices.len() {
                let diff = vertices[i]
                    .iter()
                    .zip(&vertices[j])
                    .filter(|(a, b)| a != b)
                    .count();
                if diff == 1 {
                    edges.push((i, j));
                }
            }
        }
        Tesseract {
            w,
            h,
            glow: vec![0.0; w * h],
            vertices,
            edges,
            t: 0.0,
        }
    }
}

impl Animation for Tesseract {
    fn frame(&mut self, dt: f64) -> String {
        self.t += dt;
        let t = self.t;
        let (w, h) = (self.w, self.h);
        fade_glow(&mut self.glow, 0.8f64.powf(dt * 24.0));

        let (ca, sa) = t.sin_cos();
        let (cb, sb) = (t * 2.0).sin_cos();
        let mut projected = vec![(0.0f64, 0.0f64, 0.0f64); self.vertices.len()];
        for (i, v) in self.vertices.iter().enumerate() {
            let x1 = v[0] * ca - v[3] * sa;
            let w1 = v[0] * sa + v[3] * ca;
            let y1 = v[1] * cb - v[2] * sb;
            let z1 = v[1] * sb + v[2] * cb;
            let k = 2.5 / (2.5 - w1);
            let (px, py, pz) = (x1 * k, y1 * k, z1 * k);
            let ooz = 1.0 / (pz + 4.0);
            projected[i] = (
                w as f64 / 2.0 + px * ooz * w as f64 * 0.45,
                h as f64 / 2.0 - py * ooz * h as f64 * 0.75,
                ooz,
            );
        }

        for &(a, b) in &self.edges {
            let (x0, y0, z0) = projected[a];
            let (x1, y1, z1) = projected[b];
            draw_line(&mut self.glow, w, (x0, y0, z0), (x1, y1, z1));
        }
        for &(px, py, _) in &projected {
            add_glow(&mut self.glow, w, px as i64, py as i64, 1.0);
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
