use crate::canvas::{shade, Animation, Canvas};

const RAMP: &[u8] = b" .,-~:;=!*#$@";

pub struct Plasma {
    w: usize,
    h: usize,
    t: f64,
}

impl Plasma {
    pub fn new(w: usize, h: usize) -> Self {
        Plasma { w, h, t: 0.0 }
    }
}

impl Animation for Plasma {
    fn frame(&mut self, dt: f64) -> String {
        self.t += dt;
        let t = self.t;
        let (w, h) = (self.w, self.h);
        let (cx, cy) = (w as f64 / 2.0, h as f64 / 2.0);
        let mut canvas = Canvas::new(w, h);
        for y in 0..h {
            for x in 0..w {
                let (xf, yf) = (x as f64, y as f64);
                let v = (xf * 0.12 + t).sin()
                    + (yf * 0.2 - t * 1.3).sin()
                    + ((xf + yf) * 0.09 + t * 0.7).sin()
                    + (((xf - cx).powi(2) + ((yf - cy) * 2.0).powi(2)).sqrt() * 0.15 - t * 1.1)
                        .sin();
                canvas.set(x as i64, y as i64, shade((v + 4.0) / 8.0, RAMP));
            }
        }
        canvas.render()
    }
}
