use crate::canvas::{shade, Animation, Canvas};
use crate::rng::Rng;

const RAMP: &[u8] = b" .:-=+*#%@";

pub struct Starfield {
    w: usize,
    h: usize,
    stars: Vec<[f64; 3]>,
    rng: Rng,
}

impl Starfield {
    pub fn new(w: usize, h: usize) -> Self {
        let mut rng = Rng::new();
        let count = (w * h / 14).max(60);
        let mut stars = Vec::with_capacity(count);
        for _ in 0..count {
            stars.push([
                rng.next() * 2.0 - 1.0,
                rng.next() * 2.0 - 1.0,
                0.05 + rng.next() * 0.95,
            ]);
        }
        Starfield { w, h, stars, rng }
    }
}

impl Animation for Starfield {
    fn frame(&mut self, dt: f64) -> String {
        let (w, h) = (self.w, self.h);
        let mut canvas = Canvas::new(w, h);
        let mut depth = vec![2.0f64; w * h];
        let (stars, rng) = (&mut self.stars, &mut self.rng);
        for star in stars.iter_mut() {
            star[2] -= dt * 0.55;
            if star[2] <= 0.03 {
                star[0] = rng.next() * 2.0 - 1.0;
                star[1] = rng.next() * 2.0 - 1.0;
                star[2] = 1.0;
            }
            let (x, y, z) = (star[0], star[1], star[2]);
            let sx = (w as f64 / 2.0 + x / z * w as f64 * 0.28) as i64;
            let sy = (h as f64 / 2.0 + y / z * h as f64 * 0.28) as i64;
            if sx >= 0 && sy >= 0 && (sx as usize) < w && (sy as usize) < h {
                let idx = sy as usize * w + sx as usize;
                if z < depth[idx] {
                    canvas.set(sx, sy, shade((1.0 - z).powf(0.6), RAMP));
                    depth[idx] = z;
                }
            }
        }
        canvas.render()
    }
}
